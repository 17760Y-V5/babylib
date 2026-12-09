#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "drive.hpp"
#include "pros/misc.h"
// #include "lift.hpp"
#include "pros/motors.h"
#include "auto.hpp"


void initialize() {
	Drive::init();
	Drive::zero();
	// Lift::init();
	pros::lcd::initialize();
	pros::lcd::set_text(1, "Hello PROS User!");
}

void disabled() {}

void competition_initialize() {}

void autonomous() {
	auton();
}

void opcontrol() {
	pros::Controller master(pros::E_CONTROLLER_MASTER);
	pros::Motor claw(12);
	// intakeMotors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
	while (true) {
		double rightX = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
		double leftY = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		
		/*
		double rightY = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);
		Lift::MOTORS.move(rightY);
		intakeMotors.move(master.get_digital(pros::E_CONTROLLER_DIGITAL_R1) ? 127 : (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2) ? -127 : 0));
		if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1))
			Lift::wrist_state = !Lift::wrist_state;
		if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) auton();
		Lift::HeightUpdate();
		Lift::wrist_adjust();*/
		claw.move(master.get_digital(pros::E_CONTROLLER_DIGITAL_R1) ? -127 : ((master.get_digital(pros::E_CONTROLLER_DIGITAL_R2) ? 127 : 0)));
		Drive::arcade(leftY, rightX);
		pros::delay(20);
	}
}