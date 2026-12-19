#pragma once
#include "pros/motors.h"
#include "pros/motors.hpp"
#include "Constants.hpp"
using namespace pros;
using namespace Constants;

//two different motors for the cascade
class Cascade{
    public:
    //initialize motor
    Motor CascadeRight = Motor(cascadeRight);
    Motor CascadeLeft = Motor(cascadeLeft);
    Cascade(){
    CascadeRight.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    CascadeLeft.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
}
    inline void cascadeUp(int voltage){
      CascadeRight.move(-1*voltage);
      CascadeLeft.move(voltage);
    }
    inline void cascadeDown(int voltage){
      CascadeRight.move(voltage);
      CascadeLeft.move(-1*voltage);
    }
}; 
