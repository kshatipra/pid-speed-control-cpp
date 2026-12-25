// Cruise control: reach 25 m/s (90 km/h) and hold it when a hill begins after 30 s.
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "car.hpp"
#include "pid_controller.hpp"

struct Experiment
{
    std::string name;
    PidGains gains;
};

int main()
{
    const double target = 25.0;
    const double dt = 0.05;
    const std::vector<Experiment> experiments = {
        {"P", {0.2, 0.0, 0.0}},
        {"PI", {0.2, 0.03, 0.0}},
        {"PID", {0.2, 0.03, 0.05}},
    };

    std::ofstream csv("speed.csv");
    csv << "controller,time,speed\n";
    std::cout << std::fixed << std::setprecision(2) << "Target speed: " << target << " m/s\n";

    for (const Experiment &experiment : experiments) {
        Car car;
        PidController controller(experiment.gains, 0.0, 1.0);
        double top_speed = 0.0;
        double speed_before_hill = 0.0;

        for (int step = 0; step < 1200; ++step) {  // 60 seconds
            const double time = step * dt;
            const double slope = time < 30.0 ? 0.0 : 0.05;
            if (time < 30.0) {
                speed_before_hill = car.speed();
            }
            car.drive(controller.update(target, car.speed(), dt), slope, dt);
            top_speed = std::max(top_speed, car.speed());
            csv << experiment.name << ',' << time << ',' << car.speed() << '\n';
        }
        std::cout << std::setw(3) << experiment.name << ": before the hill " << speed_before_hill
                  << ", at the end of the hill " << car.speed() << ", highest " << top_speed << "\n";
    }
    std::cout << "Saved every step to speed.csv\n";
}
