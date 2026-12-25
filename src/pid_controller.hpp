#pragma once

struct PidGains
{
    double p = 0.0;  // reacts to the error right now
    double i = 0.0;  // reacts to error that stays for a long time
    double d = 0.0;  // reacts to how fast the measured value changes
};

class PidController
{
public:
    // The output is always kept between min_output and max_output.
    PidController(PidGains gains, double min_output, double max_output);

    double update(double target, double measured, double dt);

private:
    PidGains gains_;
    double min_output_;
    double max_output_;
    double error_sum_ = 0.0;
    double last_measured_ = 0.0;
    bool is_first_update_ = true;
};
