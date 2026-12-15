#include "lift_PID.h"

#include "config.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>

namespace {

// ---- Tune these ----------------------------------------------------------
// Absolute liftenc readings in degrees (0 = where the lift sat at power-up).
// Index 0 is the bottom, so lift_height(1) goes to kPresets[1].
// Replace the example values with the encoder reading at each real height.
constexpr double kPresets[] = {0, 100, 200, 300, 400, 500, 600, 700};

constexpr double kP = 0.8;
constexpr double kI = 0.0;
constexpr double kD = 0.0;

// If the lift drives the wrong way (error grows instead of shrinking), the
// fault check below will stop it. Flip this to -1 to fix the direction.
constexpr double kMotorDirection = 1.0;
// --------------------------------------------------------------------------

constexpr int kNumPresets = sizeof(kPresets) / sizeof(kPresets[0]);
constexpr double kMaxVelocity = 200.0;   // green cartridge max rpm
constexpr double kTolerance = 2.0;       // degrees counted as "arrived"
constexpr double kLoopSeconds = 0.02;    // 20 ms loop
constexpr double kIntegralLimit = 500.0;
constexpr int kFaultCheckCycles = 50;    // 1 second
constexpr double kMinProgress = 0.5;     // degrees of error improvement required

std::atomic<double> targetDeg{0.0};
std::atomic<double> currentDeg{0.0};
std::atomic<bool> faulted{false};

void set_motors(double velocity) {
    lift_11W.move_velocity(velocity * kMotorDirection);
    lift_half.move_velocity(velocity * kMotorDirection);
}

void lift_task_fn() {
    double integral = 0.0;
    double previousError = 0.0;
    double lastTarget = targetDeg.load();
    int faultCycles = 0;
    double faultStartError = 0.0;
    bool first = true;

    while (true) {
        const std::int32_t raw = liftenc.get_position();
        if (raw == PROS_ERR) { // sensor unplugged or unreadable: never drive blind
            set_motors(0);
            faulted = true;
            pros::delay(20);
            continue;
        }

        const double current = raw / 100.0; // PROS reports centidegrees
        currentDeg = current;
        const double target = targetDeg.load();
        const double error = target - current;

        if (first || target != lastTarget) { // new setpoint: restart the controller
            integral = 0.0;
            previousError = error;
            faultCycles = 0;
            lastTarget = target;
            first = false;
        }

        if (faulted) {
            set_motors(0);
            pros::delay(20);
            continue;
        }

        double velocity = 0.0;
        if (std::abs(error) > kTolerance) {
            integral = std::clamp(integral + error * kLoopSeconds, -kIntegralLimit, kIntegralLimit);
            const double derivative = (error - previousError) / kLoopSeconds;
            velocity = std::clamp(kP * error + kI * integral + kD * derivative,
                                  -kMaxVelocity, kMaxVelocity);
        } else {
            integral = 0.0;
        }
        previousError = error;

        // Safety: if we're commanding real power for a full second and the error
        // isn't shrinking, the encoder or motor direction is wrong (or the lift is
        // jammed). Stop instead of driving against the mechanism.
        if (std::abs(velocity) > 20.0) {
            if (faultCycles == 0) faultStartError = std::abs(error);
            if (++faultCycles >= kFaultCheckCycles) {
                if (faultStartError - std::abs(error) < kMinProgress) {
                    faulted = true;
                    velocity = 0.0;
                    std::printf("LIFT FAULT: no progress toward target\n");
                }
                faultCycles = 0;
            }
        } else {
            faultCycles = 0;
        }

        set_motors(velocity); // velocity 0 + BRAKE_HOLD holds the position
        pros::delay(20);
    }
}

} // namespace

void lift_init() {
    static bool started = false;
    if (started) return;
    started = true;

    lift_11W.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    lift_half.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    liftenc.reset_position();
    targetDeg = 0.0;
    currentDeg = 0.0;
    faulted = false;

    static pros::Task liftTask([] { lift_task_fn(); }, "Lift PID Task");
}

void lift_height(int preset, bool wait) {
    preset = std::clamp(preset, 0, kNumPresets - 1);
    faulted = false; // a fresh command retries after a fault
    targetDeg = kPresets[preset];

    if (wait) {
        const std::uint32_t start = pros::millis();
        while (!faulted && pros::millis() - start < 3000) {
            if (std::abs(targetDeg.load() - currentDeg.load()) <= kTolerance) break;
            pros::delay(10);
        }
    }
}