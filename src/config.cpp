#include "auto.h"
#include "lemlib/chassis/trackingWheel.hpp"
#include "config.h"
#include "pros/colors.hpp"
#include "pros/distance.hpp"



// Controller
pros::Controller controller(pros::E_CONTROLLER_MASTER);

// Motors and Pistons
pros::Motor lift_11W(-13, pros::MotorGearset::green, pros::MotorUnits::degrees);
pros::Motor lift_half(-11, pros::MotorGearset::green, pros::MotorUnits::degrees);
pros::Motor claw(1, pros::MotorGearset::green, pros::MotorUnits::degrees);
//pros::Motor MatchLoad(4, pros::MotorGearset::blue, pros::MotorUnits::degrees);
pros::adi::DigitalOut scorepiston('A');



// Motor groups
pros::MotorGroup leftMotors({-3,-4, -5}, pros::MotorGearset::blue);
pros::MotorGroup rightMotors({8, 9,10}, pros::MotorGearset::blue);


// Sensors
pros::Imu imu(19);
pros::Distance front_sensor(20);
pros::Distance left_sensor(22);
pros::Distance right_sensor(23);
pros::Rotation liftenc(-12);
pros::Optical color_sensor_left(18);
pros::Optical color_sensor_right(19);

// Tracking Wheels
pros::Rotation verticalEnc(17);
pros::Rotation horizontalEnc(7);
lemlib::TrackingWheel vertical(&verticalEnc, lemlib::Omniwheel::NEW_2, -.5);
lemlib::TrackingWheel horizontal(&horizontalEnc, lemlib::Omniwheel::NEW_2, .5);

// Drivetrain Settings
lemlib::Drivetrain drivetrain(&leftMotors, // left motor groups
                              &rightMotors, // right motor group
                              11.75, // track width
                              lemlib::Omniwheel::NEW_325, // using new 3.25" omnis
                              450, // drivetrain rpm
                              2 // horizontal drift is 2. If we had traction wheels, it would have been 8
);

// Lateral Motion Controller
lemlib::ControllerSettings linearController(8.5, // proportional gain (kP)
                                            .04,// integral gain (kI)
                                            31, // derivative gain (kD)
                                            3, // anti windup
                                            0.5, // small error range, in inches
                                            100, // small error range timeout, in milliseconds
                                            2, // large error range, in inches
                                            500, // large error range timeout, in milliseconds
                                            115 // maximum acceleration (slew)    
);

// Angular Motion Controller
lemlib::ControllerSettings angularController(3.5, // proportional gain (kP)
                                             .04, // integral gain (kI)
                                             25, // derivative gain (kD)
                                             3, // anti windup
                                             2, // small error range, in degrees
                                             90, // small error range timeout, in milliseconds
                                             3, // large error range, in degrees
                                             500, // large error range timeout, in milliseconds
                                             0 // maximum acceleration (slew)
);

// Sensors For Odometry
lemlib::OdomSensors sensors(&vertical, // vertical tracking wheel
                            nullptr,
                            &horizontal, // horizontal tracking wheel
                            nullptr,
                            &imu // inertial sensor
);

// input curve for throttle input during driver control
lemlib::ExpoDriveCurve throttleCurve(3, // joystick deadband out of 127
                                     10, // minimum output where drivetrain will move out of 127
                                     1.019 // expo curve gain
);
 
// input curve for steer input during driver control
lemlib::ExpoDriveCurve steerCurve(3, // joystick deadband out of 127
                                  10, // minimum output where drivetrain will move out of 127
                                  1.019 // expo curve gain
);

// create the chassis
lemlib::Chassis chassis(drivetrain, linearController, angularController, sensors, &throttleCurve, &steerCurve);
