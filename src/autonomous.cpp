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
    chassis.moveToPose(9.12, -12.3, -65, 3000,{
        .forwards = false,
    });
    chassis.moveToPoint(4.85,-10.3,2000);
    chassis.swingToPoint(-3.12, -6.23,DriveSide::RIGHT, 1000,{
     });
    //run 
    chassis.moveToPoint(-3.12, -6.23,  3000,{
        .forwards = false,
    });
    //grab
    chassis.moveToPoint(-5.3, -9.75,  3000,{
        .forwards = false,
    });
    chassis.turnToPoint(8.55,-12.7, 1000);
    chassis.moveToPoint(8.55, -12.7, 2000,{
        .forwards = false,
    });
    chassis.moveToPoint(2.61, -12.18, 2000);
    chassis.turnToHeading(-34, 1000);
    chassis.moveToPoint(9.21, -23.69, 2000,{
        .forwards = false,
    });
    chassis.moveToPoint(13.11, -30.12, 2000,{
        .forwards = false,
    });
    chassis.turnToHeading(-168.1, 1000);
    chassis.moveToPoint(13.54, -17.6, 2000,{
        .forwards = false,
    });
    chassis.moveToPose(41.55, 10.2,0, 2000);
    chassis.moveToPoint(41.55, 12, 2000,{
        .forwards = false,
    });
    chassis.moveToPoint(41.55, 10.2, 2000);
    };