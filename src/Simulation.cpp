#include "Simulation.h"

#include <random>
#include <fstream>

namespace {
constexpr float kPi = 3.14159265358979323846f;
float clampf(float value, float low, float high) {
    return std::max(low, std::min(value, high));
}
}

void Simulation::notify(const std::string& text) {
    message = text;
    notificationTime = 3.0f;
}

void Simulation::spawnTraffic() {
    traffic.clear();
    overtakeState.clear();
    std::mt19937 rng(37);
    std::uniform_real_distribution<float> gap(18.0f, 62.0f);
    for (int i = 0; i < 22; ++i) {
        const int lane = (i % 2 == 0) ? -4 : -8;
        TrafficCar v;
        v.id = i;
        v.x = static_cast<float>(lane);
        v.z = 24.0f + i * gap(rng) * 0.45f;
        v.speed = 12.0f + static_cast<float>((i * 7) % 12);
        v.kind = i % 5;
        v.r = 0.16f + 0.14f * (i % 4);
        v.g = 0.2f + 0.1f * ((i + 1) % 5);
        v.b = 0.24f + 0.12f * ((i + 3) % 4);
        traffic.push_back(v);
    }
}

void Simulation::start(bool demo) {
    reset();
    demonstration = demo;
    destinationZ = demo ? 1440.0f : 6450.0f;
    screen = Screen::Driving;
    notify("Drive to the Padma Bridge toll plaza");
}

void Simulation::reset() {
    car = Car{};
    car.z = 0.0f;
    balance = 5000.0f;
    score = 1000;
    overtakes = violations = collisions = tollPaid = 0;
    elapsed = distance = maxSpeed = 0.0f;
    barrierAngle = 0.0f;
    tollPaidForRun = false;
    wallContact = false;
    engineOn = false;
    damageCooldown = overspeedCooldown = 0.0f;
    controls = Controls{};
    spawnTraffic();
    message = "Press I to start the engine";
    notificationTime = 4.0f;
}

float Simulation::roadHeight(float z) const {
    if (z < 235.0f || z > destinationZ - 130.0f)
        return 0.0f;
    const float rise = clampf((z - 235.0f) / 55.0f, 0.0f, 1.0f);
    const float fall = clampf((destinationZ - 130.0f - z) / 55.0f, 0.0f, 1.0f);
    return 5.5f * std::min(rise, fall);
}

bool Simulation::atPaymentZone() const {
    return std::abs(car.z - kTollZ) < 5.0f && std::abs(car.speed) * 3.6f < 1.0f;
}

void Simulation::payToll() {
    if (screen != Screen::Driving || tollPaidForRun) return;
    if (!atPaymentZone()) {
        notify("Stop in the toll payment zone to pay");
        return;
    }
    constexpr float privateCarToll = 750.0f;
    if (balance < privateCarToll) {
        notify("Insufficient balance - reset the mission to recover");
        return;
    }
    balance -= privateCarToll;
    tollPaid += static_cast<int>(privateCarToll);
    score += 100;
    tollPaidForRun = true;
    tollPaymentFlash = 3.0f;
    notify("Payment successful: 750 BDT - barrier opening");
}

void Simulation::updateTraffic(float dt) {
    if (!trafficEnabled) return;
    for (auto& v : traffic) {
        float targetSpeed = v.speed;
        for (const auto& other : traffic) {
            if (other.id == v.id || std::abs(other.x - v.x) > 1.0f) continue;
            const float gap = other.z - v.z;
            if (gap > 0.0f && gap < 12.0f) targetSpeed = std::min(targetSpeed, other.speed - 2.0f);
        }
        v.speed += clampf(targetSpeed - v.speed, -4.0f * dt, 3.0f * dt);
        v.z += v.speed * dt;
        if (v.z < car.z - 90.0f) {
            v.z = car.z + 140.0f + (v.id % 5) * 22.0f;
            v.x = (v.id % 2 == 0) ? -4.0f : -8.0f;
        }
        if (v.z > car.z + 220.0f) v.z = car.z - 70.0f - (v.id % 3) * 13.0f;
    }
}

void Simulation::checkCollisions() {
    if (damageCooldown > 0.0f) return;
    for (const auto& v : traffic) {
        if (std::abs(v.z - car.z) < 3.7f && std::abs(v.x - car.x) < 2.15f) {
            const float impact = std::max(0.0f, std::abs(car.speed - v.speed));
            car.health = std::max(0.0f, car.health - (12.0f + impact * 1.4f));
            car.speed *= 0.35f;
            score = std::max(0, score - 150);
            ++collisions;
            damageCooldown = 1.4f;
            collisionFlash = 0.55f;
            hazards = true;
            notify("Collision! Vehicle damaged");
            if (car.health <= 0.0f) {
                screen = Screen::Disabled;
                notify("Vehicle disabled - press R to restart");
            }
            return;
        }
    }
}

void Simulation::updateOvertaking() {
    for (const auto& v : traffic) {
        const bool sameLane = std::abs(v.x - car.x) < 1.7f;
        if (sameLane && v.z > car.z && v.z - car.z < 32.0f &&
            car.speed > v.speed + 2.0f && overtakeState.find(v.id) == overtakeState.end()) {
            overtakeState[v.id] = 1;
        }
        auto event = overtakeState.find(v.id);
        if (event != overtakeState.end() && event->second == 1 &&
            car.z > v.z + 7.0f && std::abs(v.x - car.x) > 2.0f) {
            event->second = 2;
            ++overtakes;
            score += 50;
            if (indicatorLeft || indicatorRight) score += 20;
            notify(indicatorLeft || indicatorRight ?
                   "Safe pass with indicator: +70 points" : "Safe pass: +50 points");
        }
    }
}

void Simulation::saveHighScore() const {
    std::ifstream input("highscore.txt");
    int best = 0;
    input >> best;
    if (score > best) {
        std::ofstream output("highscore.txt", std::ios::trunc);
        if (output) output << score << '\n';
    }
}

void Simulation::update(float dt) {
    dt = clampf(dt, 0.0f, 0.05f);
    if (screen != Screen::Driving) return;
    elapsed += dt;
    if (notificationTime > 0.0f) notificationTime -= dt;
    if (damageCooldown > 0.0f) damageCooldown -= dt;
    if (overspeedCooldown > 0.0f) overspeedCooldown -= dt;
    if (collisionFlash > 0.0f) collisionFlash -= dt;
    if (tollPaymentFlash > 0.0f) tollPaymentFlash -= dt;

    dayTime += dt * 0.08f;
    if (dayTime >= 24.0f) dayTime -= 24.0f;
    if (nightMode) headlights = true;
    const float roadLimit = car.z < 135.0f ? 22.2f : (car.z < 185.0f ? 8.3f : 16.7f);
    const float maxSpeed = car.health < 25.0f ? 9.0f : 50.0f;

    if (!engineOn && controls.accelerate) notify("Press I to start the engine");
    const bool throttle = controls.accelerate && engineOn && car.fuel > 0.0f;
    const float acceleration = throttle ? 4.0f : 0.0f;
    car.speed += acceleration * dt;
    const float brake = controls.brake ? 8.0f : (controls.handbrake ? 14.0f : 0.0f);
    if (brake > 0.0f) {
        if (car.speed > 0.0f) car.speed = std::max(0.0f, car.speed - brake * dt);
        else car.speed = std::max(-6.94f, car.speed - 3.0f * dt);
    } else if (!throttle) {
        const float drag = 0.35f + car.speed * car.speed * 0.006f;
        if (car.speed > 0.0f) car.speed = std::max(0.0f, car.speed - drag * dt);
        else car.speed = std::min(0.0f, car.speed + drag * dt);
    }
    car.speed = clampf(car.speed, -6.94f, maxSpeed);
    if (car.speed > roadLimit) car.speed = std::max(roadLimit, car.speed - 7.0f * dt);

    const float steerInput = (controls.left ? 1.0f : 0.0f) - (controls.right ? 1.0f : 0.0f);
    car.steering += clampf(steerInput - car.steering, -3.4f * dt, 3.4f * dt);
    const float grip = weather == Weather::Rain || rainEnabled ? 0.55f : 1.0f;
    car.heading += car.steering * (0.25f + std::min(std::abs(car.speed), 25.0f) * 0.025f) * grip * dt;
    const float oldZ = car.z;
    car.x += std::sin(car.heading) * car.speed * dt;
    car.z += std::cos(car.heading) * car.speed * dt;
    // Keep the car on its left-hand-traffic carriageway and inside the bridge rails.
    const float previousX = car.x;
    car.x = clampf(car.x, -7.25f, -1.35f);
    if (car.x != previousX) {
        if (!wallContact) {
            car.speed *= 0.55f;
            car.health = std::max(0.0f, car.health - 3.0f);
            score = std::max(0, score - 25);
            notify("Road barrier contact");
        }
        wallContact = true;
    } else {
        wallContact = false;
    }
    car.y = roadHeight(car.z);
    const float travelled = std::abs(car.z - oldZ);
    distance += travelled;
    car.wheelAngle = std::fmod(
        car.wheelAngle - car.speed * dt * 57.2958f / 0.34f, 360.0f);
    this->maxSpeed = std::max(this->maxSpeed, speedKmh());
    if (throttle) {
        car.fuel = std::max(0.0f, car.fuel - dt * (0.0014f + speedKmh() * 0.000018f));
        if (car.fuel <= 0.0f) notify("Fuel empty - engine power unavailable");
    }

    if (speedKmh() > (car.z < 135.0f ? 80.0f : (car.z < 185.0f ? 30.0f : 60.0f))
        && overspeedCooldown <= 0.0f) {
        score = std::max(0, score - 10);
        ++violations;
        overspeedCooldown = 5.0f;
        notify("Speed warning: reduce speed");
    }

    if (car.z < kBarrierZ + 3.0f && car.z > kBarrierZ - 8.0f && !tollPaidForRun) {
        const float impactSpeed = speedKmh();
        car.z = kBarrierZ - 8.0f;
        car.speed = 0.0f;
        if (impactSpeed > 5.0f) {
            score = std::max(0, score - 50);
            ++violations;
            notify("Closed toll barrier - stop and pay");
        } else {
            notify("Toll barrier closed - press E when stopped");
        }
    }
    const float barrierTarget = tollPaidForRun ? 90.0f : 0.0f;
    barrierAngle += clampf(barrierTarget - barrierAngle, -70.0f * dt, 70.0f * dt);
    if (tollPaidForRun && car.z > kBarrierZ + 12.0f) {
        // Once the player clears the gate, the paid pass remains valid for this run.
        barrierAngle = 90.0f;
    }

    if (trafficEnabled) {
        updateTraffic(dt);
        updateOvertaking();
    }
    checkCollisions();

    if (car.z >= destinationZ) {
        if (tollPaidForRun) {
            screen = Screen::Completed;
            score += 300;
            saveHighScore();
            notify("Mission completed - safe bridge crossing!");
        } else {
            car.z = destinationZ - 2.0f;
            notify("Pay the toll before entering the bridge");
        }
    }
}
