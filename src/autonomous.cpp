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
    lift_height(3);
}

extern void skills(){
    controller.print(0,0,"Skills            ");
    chassis.setPose(0,0,0);
    chassis.moveToPoint(0,-40,2000,{},false);
}
extern void alliance_stack(){
    controller.print(0,0,"Alliance Stack    ");
    chassis.setPose(0,0,0);
    chassis.moveToPose(12, -14, -45, 3000,{
        .forwards = false, 
    });
   // claw.move_velocity(600);
    chassis.moveToPoint(1.9,-4.9,2000,{
        .minSpeed = 60,
        .earlyExitRange = .5
    });
    chassis.turnToHeading(38.3,  1000,{
        .minSpeed = 60,
        .earlyExitRange = .5
     });
    //run 
    chassis.moveToPoint(-4.67, -13.7,  3000,{
        .forwards = false,
        .maxSpeed = 60,
        .minSpeed = 30,
        .earlyExitRange = .5
    });
    //grab
    chassis.moveToPose(10.93, -16.7, -90,2000,{
        .forwards = false,
        .minSpeed = 60,
        .earlyExitRange = .5
    });
    chassis.moveToPoint(4.63, -16.7, 2000,{
        .minSpeed = 60,
        .earlyExitRange = .5
    });
    chassis.turnToHeading(-34, 1000,{
        .minSpeed = -36,
        .earlyExitRange = .5
    });
    chassis.moveToPoint(12.3, -27.5, 2000,{
        .forwards = false,
        .minSpeed = 60,
        .earlyExitRange = .5
    });
    chassis.moveToPoint(17.5, -33.9, 2000,{
        .forwards = false,
        .maxSpeed = 60,
        .minSpeed = 30,
        .earlyExitRange = .5
    });
    
    chassis.moveToPose(18.2, -19.2, -165, 2000,{
        .forwards = false,
    });
    chassis.moveToPoint(18.2, -21.5, 2000,{
        .minSpeed = 60,
        .earlyExitRange = .5
    });
    chassis.moveToPose(41.55, 0,0, 2000,{
    });
    chassis.moveToPoint(41.55, 2, 2000,{
        .forwards = false,
        .minSpeed = 60,
        .earlyExitRange = .5
    });
    chassis.moveToPoint(41.55, 0, 2000);
    };