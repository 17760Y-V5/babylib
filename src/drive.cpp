#include "api.h" // IWYU pragma: keep
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "lemlib/chassis/trackingWheel.hpp"
#include "drive.hpp"
#include <cmath>

#define DRIVE_CURVE(x) (std::fabs(x) >= 2 ? ( x > 0 ? (0.37*x + std::powf(2.718,x/30) - 2.08) : (0.37*x - std::powf(2.718,-x/30) + 2.08)): 0)
#define DESATURATE_BIAS 0.3


pros::MotorGroup Drive::LEFT_MOTORS({-15, 16, -13}, pros::MotorGears::blue);
pros::MotorGroup Drive::RIGHT_MOTORS({14, 17, -11}, pros::MotorGears::blue);

lemlib::Drivetrain Drive::DRIVETRAIN(
    &Drive::LEFT_MOTORS,
    &Drive::RIGHT_MOTORS,
    2,
    lemlib::Omniwheel::NEW_275,
    450,
    2
);

pros::Imu Drive::INERTIAL(21);
pros::Rotation Drive::ROTATION_VERTICAL(5);
lemlib::TrackingWheel Drive::VERTICAL(&Drive::ROTATION_VERTICAL, lemlib::Omniwheel::NEW_2, 1);
lemlib::OdomSensors Drive::SENSORS(&Drive::VERTICAL,nullptr, nullptr ,nullptr, &Drive::INERTIAL);
lemlib::ControllerSettings Drive::LATERAL_SETTINGS(
    10,                       // proportional gain (kP)
    0,                        // integral gain (kI)
    3,                        // derivative gain (kD)
    3,               // anti windup
    1,                // small error range, in inches
    100,       // small error range timeout, in milliseconds
    3,                // large error range, in inches
    500,       // large error range timeout, in milliseconds
    20                      // maximum acceleration (slew)
);
lemlib::ControllerSettings Drive::ANGULAR_SETTINGS(
    2,                        // proportional gain (kP)
    0,                        // integral gain (kI)
    10,                       // derivative gain (kD)
    3,               // anti windup
    1,                // small error range, in inches
    100,       // small error range timeout, in milliseconds
    3,                // large error range, in inches
    500,       // large error range timeout, in milliseconds
    0                       // maximum acceleration (slew)
);
lemlib::Chassis Drive::CHASSIS(
    Drive::DRIVETRAIN, 
    Drive::LATERAL_SETTINGS, 
    Drive::ANGULAR_SETTINGS, 
    Drive::SENSORS
);

void Drive::init() {
    Drive::CHASSIS.calibrate();
}

void Drive::zero() {
    Drive::CHASSIS.setPose(0, 0, 0);
}

void Drive::arcade(int forward, int turn) {
    Drive::CHASSIS.arcade(DRIVE_CURVE((double)forward), DRIVE_CURVE((double)turn), true, DESATURATE_BIAS);
}

void Drive::arcade(double forward, double turn) {
    Drive::CHASSIS.arcade(DRIVE_CURVE(forward), DRIVE_CURVE(turn), true, DESATURATE_BIAS);
}

void Drive::curvature(double forward, double turn) {
    Drive::CHASSIS.curvature(DRIVE_CURVE(forward), DRIVE_CURVE(turn), true);
}