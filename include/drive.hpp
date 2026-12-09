#include "api.h" // IWYU pragma: keep
#include "lemlib/api.hpp" // IWYU pragma: keep

class Drive {
    public:
        static pros::MotorGroup LEFT_MOTORS;
        static pros::MotorGroup RIGHT_MOTORS;
        static lemlib::Drivetrain DRIVETRAIN;

        static pros::Imu INERTIAL;
        // static pros::Rotation ROTATION_HORIZONTAL;
        static pros::Rotation ROTATION_VERTICAL;
        // static lemlib::TrackingWheel HORIZONTAL;
        static lemlib::TrackingWheel VERTICAL;
        static lemlib::OdomSensors SENSORS;

        static lemlib::ControllerSettings LATERAL_SETTINGS;
        static lemlib::ControllerSettings ANGULAR_SETTINGS;

        static lemlib::Chassis CHASSIS;
        static void init();
        static void zero();
        static void arcade(int forward, int turn);
        static void arcade(double forward, double turn);
        static void curvature(double forward, double turn);
};