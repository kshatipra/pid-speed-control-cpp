#pragma once

// A very simple car: the engine pushes it forward, air and hills slow it down.
class Car
{
public:
    // throttle goes from 0 (none) to 1 (full). slope is the hill's steepness, 0.05 = 5 %.
    void drive(double throttle, double slope, double dt)
    {
        const double engine_force = throttle * 6000.0;
        const double air_force = 1.2 * speed_ * speed_;
        const double hill_force = mass_ * 9.81 * slope;
        speed_ += (engine_force - air_force - hill_force) / mass_ * dt;
        if (speed_ < 0.0) {
            speed_ = 0.0;
        }
    }

    double speed() const { return speed_; }  // m/s

private:
    double mass_ = 1200.0;  // kg
    double speed_ = 0.0;
};
