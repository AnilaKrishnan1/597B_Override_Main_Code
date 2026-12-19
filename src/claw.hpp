#pragma once
#include "pros/motors.h"
#include "pros/motors.hpp"
#include "Constants.hpp"
using namespace pros;
using namespace Constants;

//one claw motor
class Claw{
    public:
    //initialize motor
    Motor ClawMtr = Motor(clawMtr);
    Claw(){
    ClawMtr.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
}
    inline void open(int voltage){
      ClawMtr.move(voltage);
    }
    inline void close(int voltage){
      ClawMtr.move(-1*voltage);
    }


};  
//hi there