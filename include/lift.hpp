#include "api.h"
#include "lemlib/api.hpp"

struct Lift {
    static pros::MotorGroup MOTORS;
    static double Height;
    static pros::Rotation ROTATION;
    static void init();
    static void HeightUpdate();
    static pros::Motor wrist;
    static void wrist_adjust();
    static bool wrist_state;
};
// pros::MotorGroup intakeMotors;