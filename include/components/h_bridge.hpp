#pragma once

#include "../define.hpp"

static const char *H_BRIDGE_TAG = "H_BRIDGE";

// macros e defines importantes agrupados sob o namespace "MotorConfig"
namespace MotorConfig {

    constexpr ledc_timer_bit_t DUTY_RES = LEDC_TIMER_13_BIT;
    constexpr uint32_t MAX_DUTY = (1 << DUTY_RES) - 1;
    constexpr uint32_t MIN_DUTY = 0;

    constexpr ledc_mode_t MODE = LEDC_HIGH_SPEED_MODE;
    constexpr uint32_t FREQUENCY_HZ = 5000;

}

/*  struct que armazena as configurações de pinout de cada motor
*   mais fácil de passar configs diferentes sem ficar mudando
*   campo por campo
*/
struct MotorPinout {

    gpio_num_t motor_input_1;
    gpio_num_t motor_input_2;

    gpio_num_t motor_pwm;
    
    ledc_channel_t ledc_channel;
    ledc_timer_t ledc_timer;
    
};

class Motor {

    public:
        
        // construtor da classe precisa obrigatóriamente de uma configuração de pinout
        explicit Motor(const MotorPinout& motor_pinout);

};