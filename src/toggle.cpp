#include "toggle.h"

#include "config.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>

// Hardware objects are defined in config.cpp. These declarations are harmless
// if config.h already has them; add them there if it doesn't.
extern pros::Motor flipper;
extern pros::Optical color_sensor_left;
extern pros::Optical color_sensor_right;

namespace {

// ---- Tune these: flipper ---------------------------------------------------
constexpr double kFlipDegrees = 120.0;   // flipper travel to advance the triangle one face
constexpr int kFlipVelocity = 200;       // rpm (blue cartridge goes up to 600)
// The triangle always rotates the same way, one face per flip. If it turns the
// wrong direction, make kFlipDegrees negative.
// ---------------------------------------------------------------------------

// ---- Tune these: detection ------------------------------------------------
constexpr int kMinProximity = 120;      // 0-255, how close the logo must be to count
constexpr double kMinSaturation = 0.35; // rejects white/gray/black readings
constexpr double kRedHueMax = 25.0;     // red wraps around 0: <= 25 or >= 335
constexpr double kRedHueMin = 335.0;
constexpr double kYellowHueMin = 30.0;
constexpr double kYellowHueMax = 75.0;
constexpr double kBlueHueMin = 190.0;
constexpr double kBlueHueMax = 260.0;
constexpr int kConfirmCycles = 2;       // same color for 2 x 20 ms before acting (lower = faster)
constexpr int kSettleMs = 400;          // wait after a flip before re-reading
constexpr int kMaxFlips = 3;            // give up instead of flipping forever
// ---------------------------------------------------------------------------

enum class Seen { None, Red, Blue, Yellow };


std::atomic<bool> enabled{true};
std::atomic<bool> correct{false};
std::atomic<bool> useSelected{true};
std::atomic<int> overrideTarget{static_cast<int>(RED)};

Seen classify(pros::Optical& sensor, int& proximityOut) {
    proximityOut = sensor.get_proximity();
    const double hue = sensor.get_hue();
    const double saturation = sensor.get_saturation();
    if (proximityOut == PROS_ERR || hue == PROS_ERR_F || saturation == PROS_ERR_F) {
        proximityOut = -1;
        return Seen::None;
    }
    if (proximityOut < kMinProximity || saturation < kMinSaturation) return Seen::None;
    if (hue <= kRedHueMax || hue >= kRedHueMin) return Seen::Red;
    if (hue >= kYellowHueMin && hue <= kYellowHueMax) return Seen::Yellow;
    if (hue >= kBlueHueMin && hue <= kBlueHueMax) return Seen::Blue;
    return Seen::None;
}

// Only one sensor can see the toggle at a time (it's on one side of the robot),
// so use whichever one is closer to it and ignore the other.
Seen read_logo() {
    int leftProx = -1, rightProx = -1;
    const Seen left = classify(color_sensor_left, leftProx);
    const Seen right = classify(color_sensor_right, rightProx);
    if (left == Seen::None && right == Seen::None) return Seen::None;
    if (left == Seen::None) return right;
    if (right == Seen::None) return left;
    return leftProx >= rightProx ? left : right;
}

Seen wanted() {
    const Alliance target = useSelected ? SelectedAlliance
                                        : static_cast<Alliance>(overrideTarget.load());
    return target == RED ? Seen::Red : Seen::Blue;
}

void flip_toggle() {
    const double start = flipper.get_position();
    const double goal = start + kFlipDegrees;
    flipper.move_absolute(goal, kFlipVelocity);

    const std::uint32_t t0 = pros::millis();
    while (std::abs(flipper.get_position() - goal) > 5.0 && pros::millis() - t0 < 1500) {
        pros::delay(10);
    }
}

void toggle_task_fn() {
    int confirm = 0;
    Seen lastSeen = Seen::None;
    int flips = 0;

    while (true) {
        if (!enabled) {
            confirm = 0;
            pros::delay(20);
            continue;
        }

        const Seen seen = read_logo();
        const Seen target = wanted();

        if (seen == Seen::None) { // nothing in front of either sensor: do nothing
            confirm = 0;
            lastSeen = Seen::None;
            pros::delay(20);
            continue;
        }

        confirm = (seen == lastSeen) ? confirm + 1 : 1;
        lastSeen = seen;
        if (confirm < kConfirmCycles) {
            pros::delay(20);
            continue;
        }

        if (seen == target) {
            correct = true;
            flips = 0;
        } else {
            correct = false;
            if (flips < kMaxFlips) {
                ++flips;
                flip_toggle();
                pros::delay(kSettleMs); // let the toggle stop moving before re-reading
                confirm = 0;
            } else if (flips == kMaxFlips) {
                ++flips; // print the warning once
                std::printf("TOGGLE: gave up after %d flips\n", kMaxFlips);
            }
        }
        pros::delay(20);
    }
}

} // namespace

void toggle_task_init() {
    static bool started = false;
    if (started) return;
    started = true;

    color_sensor_left.set_led_pwm(100);
    color_sensor_right.set_led_pwm(100);
    flipper.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

    static pros::Task toggleTask([] { toggle_task_fn(); }, "Toggle Task");
}

void toggle_set_target(Alliance alliance) {
    overrideTarget = static_cast<int>(alliance);
    useSelected = false;
}

void toggle_use_selected_alliance() { useSelected = true; }

void toggle_enable(bool on) { enabled = on; }

bool toggle_is_correct() { return correct; }