#pragma once
#include <sys/_intsup.h>
#include <sys/_types.h>
#include <cmath>

namespace Constants {
    //right drivetrain
    static constexpr unsigned char rd1_p = 1; //Front right 
    static constexpr unsigned char rd2_p = 11; //5.5W right 
    static constexpr unsigned char rd3_p = 12; //End right 

    //left drivetrain
    static constexpr unsigned char ld1_p = 10; //Front left
    static constexpr unsigned char ld2_p = 20; //5.5W left
    static constexpr unsigned char ld3_p = 19; //End left

    

    //cascade
    static constexpr unsigned char cascadeMtr1 = 5; //Cascade up and down motor
    static constexpr unsigned char cascadeMtr2 = 5; //Cascade up and down motor

    //claw
    static constexpr unsigned char clawMtr = 5; //Claw motor to collect pins/cups

    //sensors
    static constexpr unsigned char horizontal_p = 5;
    static constexpr unsigned char inertial_p = 5;
    static constexpr unsigned char cascade_p = 5;

    //odom 
    constexpr double gear_ratio = ((double)36/48); 
    constexpr double wheel_circumference = 3.25;
    constexpr double start_heading = 90;

    //drivetrain
    constexpr int threshold = 10; // Joystick deadzone (7–10%)

}