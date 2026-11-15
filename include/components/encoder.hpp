#pragma once

#include "../define.hpp"

namespace EncoderConfig {

    constexpr uint32_t PCNT_HIGH_LIMIT = 10000;
    constexpr uint32_t PCNT_LOW_LIMIT = -10000;

}

struct EncoderPinout {

    char chan_code;
    gpio_num_t encoder_chan_a;
    gpio_num_t encoder_chan_b;
    
};

struct BothEncoderPinout {

    EncoderPinout encoder_1;
    EncoderPinout encoder_2;

};

class Encoder {

    public:

        explicit Encoder(const EncoderPinout& encoder_pinout) : pinout_(encoder_pinout) {}

        pcnt_unit_handle_t init_encoder(EncoderPinout *pinout);
        int get_encoder_vel(pcnt_unit_handle_t handler, EncoderPinout* pinout);
        int get_encoder_position(pcnt_unit_handle_t handler, EncoderPinout* pinout);

    private:

        EncoderPinout pinout_;
        
};