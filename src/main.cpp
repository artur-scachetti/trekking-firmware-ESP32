#include "../include/define.hpp"

#include "../include/components/h_bridge.hpp"
#include "../include/components/encoder.hpp"
#include "../include/components/motor.hpp"

const MotorPinout LEFT_MOTOR = {
    
    .motor_code = 'L',

    .motor_input_1 = GPIO_NUM_0,
    .motor_input_2 = GPIO_NUM_0,

    .motor_pwm = GPIO_NUM_0,

    .ledc_channel = LEDC_CHANNEL_0,
    .ledc_timer = LEDC_TIMER_0,

    .chan_code = '1',
    .encoder_chan_a = GPIO_NUM_0,
    .encoder_chan_b = GPIO_NUM_0

};

const MotorPhysics LEFT_PHYSICS = {

    .max_rad_s = 0,
    .min_pwm_start = 0

};

const MotorPinout RIGHT_MOTOR = {
    
    .motor_code = 'R',

    .motor_input_1 = GPIO_NUM_0,
    .motor_input_2 = GPIO_NUM_0,

    .motor_pwm = GPIO_NUM_0,

    .ledc_channel = LEDC_CHANNEL_0,
    .ledc_timer = LEDC_TIMER_0,

    .chan_code = '2',
    .encoder_chan_a = GPIO_NUM_0,
    .encoder_chan_b = GPIO_NUM_0

};

const MotorPhysics RIGHT_PHYSICS = {

    .max_rad_s = 0,
    .min_pwm_start = 0
    
};

Motor left_motor(LEFT_MOTOR, LEFT_PHYSICS);
Motor right_motor(RIGHT_MOTOR, RIGHT_PHYSICS);

extern "C" void app_main(void) {

    left_motor.init_motor();
    right_motor.init_motor();

    return; 
}