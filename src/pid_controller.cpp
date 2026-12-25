#include "pid_controller.hpp"

#include <algorithm>
#include <stdexcept>

PidController::PidController(PidGains gains, double min_output, double max_output)
    : gains_(gains), min_output_(min_output), max_output_(max_output)
{
}

double PidController::update(double target, double measured, double dt)
{
    if (dt <= 0.0) {
        throw std::invalid_argument("dt must be positive");
    }

    const double error = target - measured;

    // There is no "last value" on the first call, so the change is 0 then.
    // Using the measured value, not the error, avoids a jump when the target changes.
    const double change = is_first_update_ ? 0.0 : (measured - last_measured_) / dt;
    last_measured_ = measured;
    is_first_update_ = false;

    const double new_error_sum = error_sum_ + error * dt;
    const double output = gains_.p * error + gains_.i * new_error_sum - gains_.d * change;
    const double limited_output = std::clamp(output, min_output_, max_output_);

    // Anti-windup: at full throttle, more error sum would not help. It would only
    // have to be undone later, which makes the car shoot past the target speed.
    if (output == limited_output) {
        error_sum_ = new_error_sum;
    }
    return limited_output;
}
