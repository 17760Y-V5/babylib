#include "lift.hpp"
#include <algorithm>


pros::MotorGroup Lift::MOTORS({-8,7}, pros::MotorGears::green);
double Lift::Height = 0;
pros::Rotation Lift::ROTATION(10);
pros::Motor Lift::wrist(2, pros::MotorGears::green, pros::v5::MotorUnits::degrees);
bool Lift::wrist_state = false;


void Lift::init() {
    Lift::ROTATION.reset_position();
    Lift::Height = 0;
    Lift::MOTORS.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    wrist.tare_position();
}

void Lift::wrist_adjust() {
    wrist.move_absolute(290 * Lift::wrist_state, 200);
}

void Lift::HeightUpdate() {
    Lift::Height = Lift::ROTATION.get_position();
}