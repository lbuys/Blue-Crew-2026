#include "main.h"
#include "config.h"
#include "auto.h"
#include "lemlib/api.hpp"
#include "lift_PID.h"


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
std::string claw_direction = "Stop"; // Initialize claw direction to "Stop"

void claw_task(){
    
    while (true) {
        if (claw_direction == "Open") {
            claw.move_velocity(600);
        }
        else if (claw_direction == "Close") {
            claw.move_velocity(-600);
        }
        else {
            claw.brake();
        }
        pros::delay(20);
    }
}
void scorer_roller_task() {
    while (true) {
        scoring_roller(); // Call the scoring roller function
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
   // lift_controller_initialize();
    //get_starting_position(); // set starting position based on distance sensors
    static pros::Task clawTask([] { 
        claw_task(); 
    }, "Claw Task");
    //static pros::Task liftControlTask([] {
      //  lift_control_task();
    //}, "Lift Control Task");
    //static pros::Task scorerRollerTask([] { scorer_roller_task(); });


     //thread to for brain screen and position logging



// get a path used for pure pursuit
// this needs to be put outside a function
//ASSET(path_txt); // '.' replaced with "_" to make c++ happy
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {
    //lift_set_manual_velocity(0);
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

        //const bool aPressed = controller.get_digital(pros::E_CONTROLLER_DIGITAL_A);
        //if (aPressed && !lastA) {
            //score();
            //pistonExtended = true;
        //}
        //lastA = aPressed;
        const bool bPressed = controller.get_digital(pros::E_CONTROLLER_DIGITAL_B);
        if (bPressed && !lastB) {
            pistonExtended = !pistonExtended;
            scorepiston.set_value(pistonExtended);
        }
        lastB = bPressed;

      //  if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_Y)) {
          //  scoring_mech.move(-100);
        //} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
            //scoring_mech.move(100);
        //} else {
          //  scoring_mech.move(0);
        //}

        if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)){//down
            lift_11W.move_velocity(127);
            lift_half.move_velocity(127);
        }
        else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {//up
            lift_11W.move_velocity(-127);
            lift_half.move_velocity(-127);
        }
        else{
            lift_11W.brake();
            lift_half.brake();
        }

      //  pros::lcd::initialize(); // initialize brain screen
    //chassis.setPose(lemlib::Pose(0, 0, 0)); // set initial position to (0, 0, 0)
            //while (true) {
              //print robot location to the brain screen
            //pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
            //pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
            //pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
             // log position telemetry
          //   lemlib::telemetrySink()->info("Chassis pose: {}", chassis.getPose());
        //     // delay to save resources
        //     pros::delay(50);
      //   }
    // };

        // R1/R2 select PID stages; hold L2 with either button for manual backup.
       // const bool manualMode = controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2);
        //const bool liftUp = manualMode && controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1);
        //const bool liftDown = manualMode && controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2);
        //const int manualLiftVelocity = liftUp == liftDown ? 0 : (liftUp ? 100 : -100);
        //lift_set_manual_velocity(manualLiftVelocity);
        // Keep preset selection in the driver loop; the lift task only runs PID.
        //lift_movement_up();
        //lift_movement_down();

       pros::delay(10);

        const bool yPressed = controller.get_digital(pros::E_CONTROLLER_DIGITAL_Y);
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