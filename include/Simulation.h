#pragma once

#include <algorithm>
#include <cmath>
#include <string>
#include <unordered_map>
#include <vector>

enum class Screen { Menu, Driving, Paused, Completed, Disabled };
enum class Weather { Clear, Cloudy, Rain, Fog };

struct Car {
    float x = -4.5f;
    float z = 0.0f;
    float speed = 0.0f;
    float heading = 0.0f;
    float wheelAngle = 0.0f;
    float steering = 0.0f;
    float health = 100.0f;
    float fuel = 100.0f;
    float y = 0.0f;
};

struct TrafficCar {
    int id = 0;
    float x = 0.0f;
    float z = 0.0f;
    float speed = 0.0f;
    int kind = 0;
    float r = 0.8f, g = 0.2f, b = 0.1f;
};

struct Controls {
    bool accelerate = false, brake = false, left = false, right = false;
    bool handbrake = false;
};

class Simulation {
public:
    Screen screen = Screen::Menu;
    Weather weather = Weather::Clear;
    Car car;
    Controls controls;
    std::vector<TrafficCar> traffic;
    std::unordered_map<int, int> overtakeState;
    float balance = 5000.0f;
    int score = 1000;
    int overtakes = 0;
    int violations = 0;
    int collisions = 0;
    int tollPaid = 0;
    float elapsed = 0.0f;
    float distance = 0.0f;
    float maxSpeed = 0.0f;
    float barrierAngle = 0.0f;
    float dayTime = 12.0f;
    float cameraYaw = 0.0f;
    float cameraZoom = 1.0f;
    float notificationTime = 0.0f;
    float damageCooldown = 0.0f;
    float overspeedCooldown = 0.0f;
    float collisionFlash = 0.0f;
    float tollPaymentFlash = 0.0f;
    float destinationZ = 1440.0f;
    bool tollPaidForRun = false;
    bool engineOn = false;
    bool headlights = false;
    bool rainEnabled = false;
    bool trafficEnabled = true;
    bool nightMode = false;
    bool minimap = true;
    bool debug = false;
    bool demonstration = true;
    bool fullLength = false;
    bool showHelp = false;
    bool soundHorn = false;
    bool indicatorLeft = false, indicatorRight = false, hazards = false;
    bool cameraBack = false;
    bool electronicToll = false;
    bool wallContact = false;
    int cameraMode = 0;
    int selectedColor = 0;
    std::string message = "Press I to start the engine";

    void start(bool demo);
    void update(float dt);
    void payToll();
    void reset();
    bool atPaymentZone() const;
    float roadHeight(float z) const;
    float speedKmh() const { return std::abs(car.speed) * 3.6f; }

private:
    void spawnTraffic();
    void notify(const std::string& text);
    void updateTraffic(float dt);
    void checkCollisions();
    void updateOvertaking();
    void saveHighScore() const;
};

const float kTollZ = 155.0f;
const float kBarrierZ = 169.0f;
