#pragma once
#include "pros/motors.h"
#include "pros/motors.hpp"
#include "Constants.hpp"
using namespace pros;
using namespace Constants;

//two different motors: Clawin and intake
class Cascade{
    public:
    //initialize motor
    Motor CascadeMtr1 = Motor(cascadeMtr1);
    Motor CascadeMtr2 = Motor(cascadeMtr2);
    Cascade(){
    CascadeMtr1.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    CascadeMtr2.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
}
    inline void cascadeUp(int voltage){
      CascadeMtr1.move(-1*voltage);
      CascadeMtr2.move(-1*voltage);
    }
    inline void cascadeDown(int voltage){
      CascadeMtr1.move(voltage);
      CascadeMtr2.move(voltage);
    }
}; 
