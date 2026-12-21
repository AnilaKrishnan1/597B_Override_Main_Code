#pragma once
#include "pros/motors.h"
#include "pros/motors.hpp"
#include "Constants.hpp"
using namespace pros;
using namespace Constants;
class Claw{
   private:
    adi::DigitalOut Holder = adi::DigitalOut(claw_p, false);
    bool Holder_out = true;
    public:
    Claw(){}
    void button(){
    Holder_out=!Holder_out; 
    Holder.set_value(Holder_out);
    }
    void open(){
    Holder.set_value(false);
    }
    void close(){
    Holder.set_value(true);
    }
};  

/*
// Motorized claw code
class Claw{
    public:
    //initialize motor
    //one claw motor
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
*/
