#pragma once

#include "../define.hpp"

void single_motor_test(MotorPinout& motor_pinout, float pwm);
void both_motors_test(MotorPinout& left_motor_pinout, MotorPinout& right_motor_pinout);

void pwm_motor_test(MotorPinout& left_motor_pinout, MotorPinout& right_motor_pinout);
