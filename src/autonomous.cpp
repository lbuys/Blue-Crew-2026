#include "auto.h"
#include "config.h"
#include "pros/motors.h"
#include "pros/rtos.hpp"
#include "lift_PID.h"
#include "main.h"
#include "lift_PID.h"




extern void toggle() {
    controller.print(0, 0, "Toggle             ");
    chassis.setPose(0, 0, 0);
    // Run each leg synchronously so the next target does not cancel this one.
    liftMotors.move_velocity(127);
    pros::delay(500);
    claw.move_velocity(600);
    pros::delay(500);
    liftMotors.move_velocity(-127);
    pros::delay(500);
    claw.move_velocity(-600);
    pros::delay(500);


}

extern void skills(){
    controller.print(0,0,"Skills            ");
    chassis.setPose(0,0,0);
    chassis.moveToPoint(0,-40,2000,{},false);
}
extern void alliance_stack(){
    controller.print(0,0,"Alliance Stack    ");
    chassis.setPose(0,0,0);
    chassis.moveToPoint(0,-6,2000,{ .forwards = false}); //get off wall
    chassis.moveToPose(12.5, -14, -45, 3000,{ .forwards = false,  });//alliance
   // claw.move_velocity(600); //Preload
    chassis.moveToPoint(1.9,-4.9,2000,{});//move off goal #1
    chassis.turnToHeading(38.3,  1000,{});//turn towards pin
    chassis.moveToPoint(-4.67, -13.7,  3000,{.forwards = false,.maxSpeed = 60, });//grab
    chassis.moveToPose(10.93, -14, -90,2000,{ .forwards = false, });//alliance 2
    chassis.moveToPoint(1, -16.7, 2000,{});//back off goal #2
    chassis.turnToHeading(-28, 1000,{ });//turn towards pin
    chassis.moveToPoint(12.3, -27.5, 2000,{ .forwards = false, });//drive to
    chassis.moveToPoint(17.5, -33.9, 2000,{ .forwards = false, .maxSpeed = 60, });//grab
    chassis.moveToPose(18.2, -19.2, -165, 2000,{ .forwards = false, });//alliance 3
    chassis.moveToPoint(18.2, -30, 2000,{ });//back off goal #3
    chassis.moveToPose(41.55, 20,0, 2000,{});//go towards toggle
    chassis.moveToPoint(41.55, 0, 2000,{ });//push toggle
    chassis.moveToPoint(41.55, 5, 2000,{ .forwards = false,});//back off toggle
    chassis.moveToPoint(41.55, -8, 2000);//move to toggle
    chassis.moveToPoint(41.55, 6, 2000,{ .forwards = false,});//back off toggle
    };