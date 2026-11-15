#pragma once

#include "../define.hpp"

// macros e defines importantes agrupados sob o namespace "HBridgeConfig"
namespace HBridgeConfig {

    constexpr ledc_timer_bit_t LEDC_DUTY_RES = LEDC_TIMER_13_BIT;
    constexpr uint32_t MAX_DUTY = (1 << LEDC_DUTY_RES) - 1;
    constexpr uint32_t MIN_DUTY = 0;

    constexpr ledc_mode_t LEDC_MODE = LEDC_HIGH_SPEED_MODE;
    constexpr uint32_t LEDC_FREQUENCY_HZ = 5000;

}

/*  struct que armazena as configurações de pinout de cada motor
*   mais fácil de passar configs diferentes sem ficar mudando
*   campo por campo
*/
struct HBridgePinout {

    gpio_num_t motor_input_1;
    gpio_num_t motor_input_2;

    gpio_num_t motor_pwm;
    
    ledc_channel_t ledc_channel;
    ledc_timer_t ledc_timer;
    
};

class HBridge {

    public:
        
        // construtor da classe precisa obrigatóriamente de uma configuração de pinout
        explicit HBridge(const HBridgePinout& hbridge_pinout) : pinout_(hbridge_pinout) {}

        esp_err_t init_hbridge(HBridgePinout* pinout);
        esp_err_t update_motor(HBridgePinout* pinout, float pwm_f);

    private:

        HBridgePinout pinout_;

        static esp_err_t _set_forward(HBridgePinout* pinout);
        static esp_err_t _set_backward(HBridgePinout* pinout);
};