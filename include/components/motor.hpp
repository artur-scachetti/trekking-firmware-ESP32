#pragma once

#include "../define.hpp"
#include "h_bridge.hpp"
#include "encoder.hpp"

struct MotorPinout {

    char motor_code;

    gpio_num_t motor_input_1;
    gpio_num_t motor_input_2;

    gpio_num_t motor_pwm;

    gpio_num_t motor_standby;
    
    ledc_channel_t ledc_channel;
    ledc_timer_t ledc_timer;

    char chan_code;
    gpio_num_t encoder_chan_a;
    gpio_num_t encoder_chan_b;

};

struct MotorPhysics {

    float max_rad_s;
    float min_pwm_start;

};

class Motor {

    public:

        Motor(const MotorPinout& pinout, const MotorPhysics& physics);
        
        const MotorPinout& get_pinout() const {
            return pinout_;
        }

        const MotorPhysics& get_physics() const {
            return physics_;
        }
        
        esp_err_t init_motor();

        esp_err_t motor_apply_speed(float rads);
        esp_err_t set_pwm(float pwm);
        int get_position();

    private:

        MotorPinout pinout_;
        MotorPhysics physics_;

        HBridge hbridge_;
        Encoder encoder_;

        pcnt_unit_handle_t encoder_handler_ = NULL;

};


