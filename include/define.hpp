#pragma once

#include <stdbool.h>
#include <math.h>
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <algorithm>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/queue.h"

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "driver/i2c_slave.h"
#include "driver/pulse_cnt.h"

#include "esp_log.h"
#include "esp_timer.h"
#include "esp_err.h"

#include "components/motor.hpp"

#define HIGH            1
#define LOW             0

/* =================== DEF. GPIOs =================== */

// Motor esquerdo
#define LEFT_INPUT_1       GPIO_NUM_27
#define LEFT_INPUT_2       GPIO_NUM_14
#define LEFT_PWM           GPIO_NUM_13

// Motor direito
#define RIGHT_INPUT_1      GPIO_NUM_25
#define RIGHT_INPUT_2      GPIO_NUM_33
#define RIGHT_PWM          GPIO_NUM_32

// Encoders
#define LEFT_ENC_CHA       GPIO_NUM_36
#define LEFT_ENC_CHB       GPIO_NUM_39

#define RIGHT_ENC_CHA      GPIO_NUM_35
#define RIGHT_ENC_CHB      GPIO_NUM_34

// Ponte H - TB6612FNG
#define MOTOR_STBY         GPIO_NUM_26

// Servo de direção - MG996R
#define SERVO_PWM            GPIO_NUM_17 //claudinho sugeriu 18 mas pelo que vi ta 17
#define SERVO_MIN_ANGLE      -45.0f
#define SERVO_MAX_ANGLE       45.0f
#define SERVO_MIN_PULSE_US   1000.0f
#define SERVO_MAX_PULSE_US   2000.0f

#define MAX_RAD_S 0.0f
#define MIN_PWM_START 0.0f //definir valores

// Encoder e PID de cada motor (preencher após o tuning)
#define TICKS_PER_REV      0.0f

#define LEFT_KP            0.0f
#define LEFT_KI            0.0f
#define LEFT_KD            0.0f

#define RIGHT_KP           0.0f
#define RIGHT_KI           0.0f
#define RIGHT_KD           0.0f


const MotorPinout servo_pinout = {
    'S',
    GPIO_NUM_NC, GPIO_NUM_NC,
    SERVO_PWM,
    GPIO_NUM_NC,
    LEDC_CHANNEL_0, LEDC_TIMER_0,
    'S', GPIO_NUM_NC, GPIO_NUM_NC,
    MotorType::SERVO
};

const MotorPhysics servo_physics = {
    0.0f, 0.0f,
    SERVO_MIN_ANGLE, SERVO_MAX_ANGLE,
    SERVO_MIN_PULSE_US, SERVO_MAX_PULSE_US
};

const MotorPhysics left_physics = {
    MAX_RAD_S, MIN_PWM_START,
    0.0f, 0.0f, 0.0f, 0.0f,
    TICKS_PER_REV,
    {LEFT_KP, LEFT_KI, LEFT_KD}     // PIDconstants
};

const MotorPhysics right_physics = {
    MAX_RAD_S, MIN_PWM_START,
    0.0f, 0.0f, 0.0f, 0.0f,
    TICKS_PER_REV,
    {RIGHT_KP, RIGHT_KI, RIGHT_KD}     // PIDconstants
};

Motor servo(servo_pinout, servo_physics);