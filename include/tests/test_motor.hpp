#pragma once

#include "../define.hpp"

#include "../components/h_bridge.hpp"
#include "../components/encoder.hpp"
#include "../components/motor.hpp"

void single_motor_test(MotorPinout& motor_pinout, MotorPhysics& motor_physics, float pwm);

void both_motors_test(MotorPinout& left_motor_pinout, MotorPinout& right_motor_pinout, 
                        MotorPhysics& left_motor_physics, MotorPhysics& right_motor_physics,
                        float left_pwm, float right_pwm);

void pwm_motor_test(MotorPinout& left_motor_pinout, MotorPinout& right_motor_pinout, 
                        MotorPhysics& left_motor_physics, MotorPhysics& right_motor_physics,
                        float max_rads);

void complete_motor_test(MotorPinout& left_motor_pinout, MotorPinout& right_motor_pinout, 
                        MotorPhysics& left_motor_physics, MotorPhysics& right_motor_physics,
                        float pwm, float max_rads);
