#include "auto.hpp"
#include "drive.hpp"

void auton() {
    Drive::zero();
    Drive::CHASSIS.calibrate();
    Drive::CHASSIS.setPose(0,0,0);

    Drive::CHASSIS.moveToPose(10, 24, 90, 2000, {
        .forwards = true,
        .lead = .8,
        .maxSpeed = 90,
        
    });
}