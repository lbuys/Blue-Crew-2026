#include "auto.h"
#include "config.h"
#include "pros/motors.h"
#include "pros/rtos.hpp"
#include "lift_PID.h"





extern void toggle() {
    controller.print(0, 0, "Toggle             ");
    chassis.setPose(0, 0, 0);
    // Run each leg synchronously so the next target does not cancel this one.
    chassis.moveToPoint(0, 10, 5000, {
        .minSpeed = 60,
        .earlyExitRange = .5
    }, false);
    chassis.moveToPoint(10, 10, 5000, {
        .minSpeed = 60,
        .earlyExitRange = .5
    }, false);
    chassis.moveToPoint(10, 0, 5000, {
        .minSpeed = 60,
        .earlyExitRange = .5
    }, false);
    chassis.moveToPoint(0, 0, 5000, {
        .minSpeed = 60,
        .earlyExitRange = .5
    },false);
}

extern void skills(){
    controller.print(0,0,"Skills            ");
    chassis.setPose(0,0,0);
    chassis.moveToPoint(0,-40,2000,{},false);
}
extern void alliance_stack(){
    controller.print(0,0,"Alliance Stack    ");
    chassis.setPose(0,0,0);
    chassis.moveToPose(-8.4, -15.9, 52, 3000,{
        .forwards = false,
    });
    chassis.moveToPoint(-3.1,-12.0,2000);
    chassis.turnToHeading(17.2, 1000);
    //run 
    chassis.moveToPose(-12.12, -35.24, 22.42, 3000,{
        .forwards = false,
    });
    chassis.turnToHeading(148, 1000);
    chassis.moveToPoint(-14, -26, 2000,{
        .forwards = false,
    });
    chassis.moveToPoint(-11.68, -31.46, 2000);
    chassis.turnToHeading(104.37, 1000);
    chassis.moveToPose(-36.4, -23.8, 109,2000,{
        .forwards = false,
    });
    chassis.turnToHeading(255.4, 1000);
    chassis.moveToPoint(-24.6, -19.6, 2000,{
        .forwards = false,
    });
    chassis.moveToPoint(-44.5, -23.4, 2000);
    chassis.moveToPose(3.5, -9.7, 270,5000,{
        .forwards = false,
    });
};