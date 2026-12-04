#include "../include/define.hpp"

#include "../include/components/h_bridge.hpp"
#include "../include/components/encoder.hpp"
#include "../include/components/motor.hpp"
#include "../include/tests/test_motor.hpp"


const MotorPinout LEFT_MOTOR = {
    
    .motor_code = 'L',

    .motor_input_1 = GPIO_NUM_14,
    .motor_input_2 = GPIO_NUM_27,   

    .motor_pwm = GPIO_NUM_13,

    .motor_standby = GPIO_NUM_26,

    .ledc_channel = LEDC_CHANNEL_0,
    .ledc_timer = LEDC_TIMER_0,

    .chan_code = '1',
    .encoder_chan_a = GPIO_NUM_36,
    .encoder_chan_b = GPIO_NUM_39

};

const MotorPhysics LEFT_PHYSICS = {

    .max_rad_s = 0,
    .min_pwm_start = 0

};

const MotorPinout RIGHT_MOTOR = {
    
    .motor_code = 'R',

    .motor_input_1 = GPIO_NUM_25,
    .motor_input_2 = GPIO_NUM_33,

    .motor_pwm = GPIO_NUM_32,

    //.motor_standby = GPIO_NUM_26,

    .ledc_channel = LEDC_CHANNEL_1,
    .ledc_timer = LEDC_TIMER_1,

    .chan_code = '2',
    .encoder_chan_a = GPIO_NUM_35,
    .encoder_chan_b = GPIO_NUM_34

};

const MotorPhysics RIGHT_PHYSICS = {

    .max_rad_s = 0,
    .min_pwm_start = 0
    
};

Motor left_motor(LEFT_MOTOR, LEFT_PHYSICS);
Motor right_motor(RIGHT_MOTOR, RIGHT_PHYSICS);
//Motor servo_motor(servo_motor)

extern "C" void app_main(void) {

    left_motor.init_motor();
    right_motor.init_motor();

    //single_motor_test(right_motor, HBridgeConfig::MAX_DUTY * 0.7f); // porcentagem da velocidade, nesse caso 70%
    both_motors_test(right_motor, left_motor, HBridgeConfig::MAX_DUTY, HBridgeConfig::MAX_DUTY);

    servo_test(servo, 5.0f);
    
    return; 
}