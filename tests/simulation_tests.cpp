#include "Simulation.h"

#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    Simulation g;
    g.start(true);
    assert(g.screen == Screen::Driving);
    const float initial = g.car.speed;
    g.engineOn = true;
    g.controls.accelerate = true;
    for (int i = 0; i < 100; ++i) g.update(.02f);
    assert(g.car.speed > initial);
    assert(g.car.z > 0.0f);
    assert(g.car.wheelAngle < 0.0f);
    assert(g.speedKmh() <= 80.0f + 0.1f);
    g.controls.accelerate = false;
    g.controls.brake = true;
    const float beforeBrake = g.car.speed;
    for (int i = 0; i < 20; ++i) g.update(.02f);
    assert(g.car.speed < beforeBrake);

    g.controls.brake = false;
    g.car.z = kTollZ;
    g.car.speed = 0;
    const float oldBalance = g.balance;
    g.payToll();
    assert(g.balance == oldBalance - 750.0f);
    g.payToll();
    assert(g.balance == oldBalance - 750.0f);
    assert(g.tollPaidForRun);
    g.update(.5f);
    assert(g.barrierAngle > 0.0f);

    g.start(true);
    g.car.z = kTollZ;
    g.car.speed = 0;
    g.balance = 200;
    g.payToll();
    assert(!g.tollPaidForRun && g.balance == 200);

    g.start(true);
    g.engineOn = true;
    g.car.z = kBarrierZ - 2;
    g.car.speed = 8;
    g.update(.03f);
    assert(g.car.z <= kBarrierZ - 8);

    g.start(true);
    g.car.fuel = .001f;
    g.engineOn = true;
    g.controls.accelerate = true;
    g.update(.05f);
    assert(g.car.fuel < .001f);

    g.start(true);
    g.car.x = 0.0f;
    g.update(.02f);
    assert(g.car.x >= -7.25f && g.car.x <= -1.35f);

    g.start(true);
    g.car.x = g.traffic.front().x;
    g.car.z = g.traffic.front().z;
    g.car.speed = 10;
    g.update(.02f);
    assert(g.collisions == 1);
    assert(g.car.health < 100);

    g.start(true);
    g.car.x = -4.5f;
    g.car.z = 40.0f;
    g.car.speed = 20.0f;
    g.traffic.front().x = -4.5f;
    g.traffic.front().z = 46.0f;
    g.traffic.front().speed = 2.0f;
    g.update(.02f);
    g.car.x = -7.0f;
    g.car.z = 60.0f;
    g.update(.02f);
    assert(g.overtakes == 1);
    const int overtakeScore = g.score;
    g.update(.02f);
    assert(g.overtakes == 1 && g.score == overtakeScore);

    g.screen = Screen::Paused;
    const float pausedZ = g.car.z;
    g.update(.05f);
    assert(g.car.z == pausedZ);
    std::cout << "Simulation logic tests passed.\n";
}
