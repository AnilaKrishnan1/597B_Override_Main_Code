#include "main.h"
#include "drivetrain.hpp"
#include "intake.hpp"
#include "constants.hpp"
#include "autons.hpp"
#include "cascade.hpp"
//#include "vex.h"
//#include <pros/screen.hpp>
using namespace pros;
Intake intake;
Cascade cascade;

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {
  // . . .
}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {
  // . . .
}
void rightAuton() {
    //chassis.pid_drive_set(3_in, 70, false);
  // Spins intake to intake preload
   // c::delay(1000);
   
    chassis.pid_drive_set(12.5_in, 70, false); // Moves forward to alliance goal
    intake.in(0);
    c::delay(900);
    chassis.pid_turn_set(90_deg,80); // Turns to alliance goal
    c::delay(500);
    intake.in(127); 
    c::delay(900);
    chassis.pid_drive_set(-2.5_in, 70, false); 
    cascade.clawUp(127);
    c::delay(500); 
    cascade.clawDown(0);
    c::delay(2000); // Moves claw down for set amount of time
    cascade.clawDown(0);
    intake.out(127); // Outtake pin
    
   /* c::delay(900);
    chassis.pid_drive_set(-11_in, 70, false); 
    c::delay(500);
    chassis.pid_turn_set(90_deg,80); // Turns to toggle
    chassis.pid_drive_set(10_in, 70, false); 
    */
    
    /*
    chassis.pid_drive_set(7_in, 70, false); 
    c::delay(500);
    chassis.pid_turn_set(180_deg,80);
    c::delay(1500);
    chassis.pid_drive_set(12_in, 500, false); // Rams into toggle
    c::delay(2000);
    chassis.pid_drive_set(-8_in, 70, false); 
    c::delay(2000);
    chassis.pid_drive_set(11_in, 127, false); // Rams into toggle again
    ::delay(1500);
    chassis.pid_drive_set(-3_in, 70, false); 
    */
}
void skillsAuton() {
  chassis.pid_drive_set(37_in, 70, false); 
  /*
    chassis.pid_drive_set(12.5_in, 70, false); // Moves forward to alliance goal
    intake.in(0);
    c::delay(900);
    chassis.pid_turn_set(90_deg,80); // Turns to alliance goal
    c::delay(500);
    intake.in(127); 
    c::delay(900);
    chassis.pid_drive_set(-3_in, 70, false); 
    cascade.clawUp(127);
    c::delay(300); 
    cascade.clawDown(0);
    c::delay(2000); // Moves claw down for set amount of time
    cascade.clawDown(0);
    intake.out(127); // Outtake pin
    c::delay(700); 
    chassis.pid_drive_set(5_in, 70, false); 
    c::delay(800); 
    chassis.pid_turn_set(-90_deg,80);
    c::delay(700); 
    chassis.pid_drive_set(10_in, 70, false); 
    */
}
void leftAuton() {
    intake.in(127); // Spins intake to intake preload
    cascade.clawUp(127); 
    chassis.pid_drive_set(15_in, 70, false); // Moves forward to alliance goal
    intake.in(0);
    cascade.clawUp(0);
    c::delay(500);
    chassis.pid_turn_set(-90_deg,80); // Turns to alliance goal
    cascade.clawDown(127);
    c::delay(900); // Moves claw down for set amount of time
    cascade.clawDown(0);
    intake.out(127); // Outtake pin
    c::delay(900);
    chassis.pid_drive_set(-11_in, 70, false); 
    c::delay(500);
    chassis.pid_turn_set(-90_deg,80); // Turns to toggle
    chassis.pid_drive_set(10_in, 70, false); 
    chassis.pid_drive_set(5_in, 100, false); // Rams into toggle
    c::delay(500);
    chassis.pid_drive_set(-4_in, 70, false); 
    c::delay(500);
    chassis.pid_drive_set(6_in, 100, false); // Rams into toggle again
}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
  chassis.pid_targets_reset(); // Resets PID targets to 0
  chassis.drive_imu_reset();                  // Reset gyro position to 0
  chassis.drive_sensor_reset();               // Reset drive sensors to 0
  chassis.odom_xyt_set(0_in, 0_in, 0_deg);    // Set the current position
  rightAuton();
  //skillsAuton();
}
/**
 * Simplifies printing tracker values to the brain screen
 */
void screen_print_tracker(ez::tracking_wheel *tracker, std::string name, int line) {
  std::string tracker_value = "", tracker_width = "";
  // Check if the tracker exists
  if (tracker != nullptr) {
    tracker_value = name + " tracker: " + util::to_string_with_precision(tracker->get());             // Make text for the tracker value
    tracker_width = "  width: " + util::to_string_with_precision(tracker->distance_to_center_get());  // Make text for the distance to center
  }
  ez::screen_print(tracker_value + tracker_width, line);  // Print final tracker text
}

/**
 * Ez screen task
 * Adding new pages here will let you view them during user control or autonomous
 * and will help you debug problems you're having
 */
void ez_screen_task() {
  while (true) {
    // Only run this when not connected to a competition switch
    if (!pros::competition::is_connected()) {
      // Blank page for odom debugging
      if (chassis.odom_enabled() && !chassis.pid_tuner_enabled()) {
        // If we're on the first blank page...
        if (ez::as::page_blank_is_on(0)) {
          // Display X, Y, and Theta
          ez::screen_print("x: " + util::to_string_with_precision(chassis.odom_x_get()) +
                               "\ny: " + util::to_string_with_precision(chassis.odom_y_get()) +
                               "\na: " + util::to_string_with_precision(chassis.odom_theta_get()),
                           1);  // Don't override the top Page line

          // Display all trackers that are being used
          screen_print_tracker(chassis.odom_tracker_left, "l", 4);
          screen_print_tracker(chassis.odom_tracker_right, "r", 5);
          screen_print_tracker(chassis.odom_tracker_back, "b", 6);
          screen_print_tracker(chassis.odom_tracker_front, "f", 7);
        }
      }
    }

    // Remove all blank pages when connected to a comp switch
    else {
      if (ez::as::page_blank_amount() > 0)
        ez::as::page_blank_remove_all();
    }

    pros::delay(ez::util::DELAY_TIME);
  }
}
pros::Task ezScreenTask(ez_screen_task);

/**
 * Gives you some extras to run in your opcontrol:
 * - run your autonomous routine in opcontrol by pressing DOWN and B
 *   - to prevent this from accidentally happening at a competition, this
 *     is only enabled when you're not connected to competition control.
 * - gives you a GUI to change your PID values live by pressing X
 */
void ez_template_extras() {
  // Only run this when not connected to a competition switch
  if (!pros::competition::is_connected()) {
    // PID Tuner
    // - after you find values that you're happy with, you'll have to set them in auton.cpp

    // Enable / Disable PID Tuner
    //  When enabled:
    //  * use A and Y to increment / decrement the constants
    //  * use the arrow keys to navigate the constants
    if (master.get_digital_new_press(DIGITAL_X))
      chassis.pid_tuner_toggle();

    // Trigger the selected autonomous routine
    if (master.get_digital(DIGITAL_B) && master.get_digital(DIGITAL_DOWN)) {
      pros::motor_brake_mode_e_t preference = chassis.drive_brake_get();
      autonomous();
      chassis.drive_brake_set(preference);
    }

    // Allow PID Tuner to iterate
    chassis.pid_tuner_iterate();
  }

  // Disable PID Tuner when connected to a comp switch
  else {
    if (chassis.pid_tuner_enabled())
      chassis.pid_tuner_disable();
  }
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {
  // This is preference to what you like to drive on
  chassis.drive_brake_set(MOTOR_BRAKE_COAST);
  
  while (true) {
    // Gives you some extras to make EZ-Template ezier
    ez_template_extras();

    //chassis.opcontrol_tank();  // Tank control
    chassis.opcontrol_arcade_standard(ez::SPLIT);   // Standard split arcade
    // chassis.opcontrol_arcade_standard(ez::SINGLE);  // Standard single arcade
    // chassis.opcontrol_arcade_flipped(ez::SPLIT);    // Flipped split arcade
    // chassis.opcontrol_arcade_flipped(ez::SINGLE);   // Flipped single arcade
   	//intake
		if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
			intake.in(127);
		} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)){
			intake.out(127);
		} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
      cascade.cascadeUp(127);
		} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)){
			cascade.cascadeDown(127);
		} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_UP)){
			cascade.clawUp(127);
		} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)){
			cascade.clawDown(127);
		} else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_X)){
      cascade.allUp(127);
		} else {
			intake.in(0);
      cascade.cascadeUp(0);
      cascade.clawUp(0);
		}


    pros::delay(ez::util::DELAY_TIME);  // This is used for timer calculations!  Keep this ez::util::DELAY_TIME
  }
}