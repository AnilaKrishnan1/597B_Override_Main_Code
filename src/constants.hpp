#pragma once
#include <sys/_intsup.h>
#include <sys/_types.h>
#include <cmath>

namespace Constants {
    //right drivetrain
    static constexpr unsigned char rd1_p = 20; //Front right 
    static constexpr unsigned char rd2_p = 19; //5.5W right 
    static constexpr unsigned char rd3_p = 15; //End right 

    //left drivetrain
    static constexpr unsigned char ld1_p = 14; //Front left
    static constexpr unsigned char ld2_p = 4; //5.5W left
    static constexpr unsigned char ld3_p = 13; //End left

    

    //cascade
    static constexpr unsigned char cascadeLeft = 12; //Cascade up and down motor left
    static constexpr unsigned char cascadeRight = 10; //Cascade up and down motor right

    //claw
    //static constexpr unsigned char clawMtr = 5; //Claw motor to collect pins/cups
    static constexpr unsigned char claw_p = 'A';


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