#include "main.h"
#include "config.h"
#include "auto.h"
#include "lemlib/api.hpp"
#include "lift_PID.h"
#include "toggle.h"
#pragma once
#include <atomic>

enum class ClawDirection {
    Open,
    Close,
    Stop
};

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */

void lvgl_task() {
    while (true) {
        lv_timer_handler(); // Handle LVGL tasks
        pros::delay(5); // Small delay to prevent CPU hogging
    }
}
std::atomic<ClawDirection> claw_direction{ClawDirection::Stop};

void claw_task() {
    while (true) {
        const auto direction = claw_direction.load(std::memory_order_relaxed);

        switch (direction) {
            case ClawDirection::Open:
                claw.move_velocity(200);
                break;

            case ClawDirection::Close:
                claw.move_velocity(-200);
                break;

            case ClawDirection::Stop:
            default:
                claw.brake();
                break;
        }

        pros::delay(20);
    }
}
void initialize() {
    // Load and refresh the selector immediately so it is visible during
    // pre-autonomous sensor calibration.
    lvgl_initialize();
    
    static pros::Task lvglTask([] {
        lvgl_task(); 
    }, "LVGL Task");
    
    chassis.calibrate(); // calibrate sensors after the selector is already running
    
    static pros::Task clawTask([] { 
    claw_task(); 
    }, "Claw Task");
    
    lift_init(); // Initialize the lift PID controller

    toggle_task_init(); // Initialize the toggle task
}

void disabled() {
}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {
    // PROS calls this during pre-autonomous when competition control is active.
    show_auton_selector_screen();
}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
    //lift_set_manual_velocity(0);

    if (SelectedAlliance == BLUE) {
        controller.print(0,0,  "BLUE");
    }
    else if (SelectedAlliance == RED){
        controller.print(0, 0,  "RED");
    }
    pros::delay(100); // Wait for a second to display the alliance color
    get_selected_auton();
}

void opcontrol() {
    //lift_set_manual_velocity(0);
    bool lastA = false;
    bool lastB = false;
    bool pistonExtended = false;
    bool score = true;
    
    while (true) {
        // get joystick positions
        int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        // move the chassis with curvature drive
        chassis.arcade(leftY, rightX);

        const bool bPressed = controller.get_digital(pros::E_CONTROLLER_DIGITAL_B);
        if (bPressed && !lastB) {
            pistonExtended = !pistonExtended;
            piston.set_value(pistonExtended);
        }
        lastB = bPressed;
//lift control
        if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)){//down
            liftMotors.move_velocity(127);
        }
        else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {//up
            liftMotors.move_velocity(-127);
        }
        else{
            liftMotors.brake();
        }
//Posistion tracking telemetry
    //*    pros::lcd::initialize(); // initialize brain screen
   // chassis.setPose(lemlib::Pose(0, 0, 0)); // set initial position to (0, 0, 0)
        //    while (true) {
              //print robot location to the brain screen
           //     pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
           //     pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
           //     pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
            //  log position telemetry
         //       lemlib::telemetrySink()->info("Chassis pose: {}", chassis.getPose());
        //     // delay to save resources
       //         pros::delay(50);
   //     }
   //  };

     //  pros::delay(10);
//claw control
    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)){
    claw.move_velocity(600);
}
    else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)){
    claw.move_velocity(-600);
}
    else {
    claw.brake();    
}
    
    };


}