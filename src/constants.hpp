#pragma once
#include <sys/_intsup.h>
#include <sys/_types.h>
#include <cmath>

namespace Constants {
    //right drivetrain
    static constexpr unsigned char rd1_p = 20; //Front right 
    static constexpr unsigned char rd2_p = 1; //5.5W right 
    static constexpr unsigned char rd3_p = 16; //End right 

    //left drivetrain
    static constexpr unsigned char ld1_p = 18; //Front left
    static constexpr unsigned char ld2_p = 17; //5.5W left
    static constexpr unsigned char ld3_p = 11; //End left

    

    //cascade
    static constexpr unsigned char cascadeMtr1 = -15; //Cascade up and down motor left
    static constexpr unsigned char cascadeMtr2 = 19; //Cascade up and down motor

    //claw
    static constexpr unsigned char clawMtr = 5; //Claw motor to collect pins/cups

    //sensors
    static constexpr unsigned char vertical_p = 5; // Vertical tracking wheel
    static constexpr unsigned char inertial_p = 5; // Inertial sensor
    static constexpr unsigned char cascade_p = 5; // Cascade rotation sensor

    //odom 
    constexpr double gear_ratio = ((double)36/48); 
    constexpr double wheel_circumference = 3.25;
    constexpr double start_heading = 90;

    //drivetrain
    constexpr int threshold = 10; // Joystick deadzone (7–10%)

}