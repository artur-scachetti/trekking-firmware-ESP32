#pragma once

extern "C" {

    #include <stdbool.h>
    #include <math.h>

    #include "freertos/FreeRTOS.h"
    #include "freertos/task.h"

    #include "driver/gpio.h"
    #include "driver/ledc.h"
    #include "driver/i2c.h"
    #include "driver/uart.h"
    #include "driver/pulse_cnt.h"

    #include "esp_log.h"
    #include "esp_timer.h"

    #include "components/h_bridge.hpp"
    #include "components/encoder.hpp"
    #include "components/pid.hpp"
    #include "components/motor.hpp"

    #include "tests/test_motor.hpp"

}

#define HIGH            1
#define LOW             0

/* =================== DEF. GPIOs =================== */

#define LEFT_INPUT_1
#define LEFT_INPUT_2
#define LEFT_PWM

#define RIGHT_INPUT_1
#define RIGHT_INPUT_2
#define RIGHT_PWM

#define LEFT_ENC_CHA
#define LEFT_ENC_CHB

#define RIGHT_ENC_CHA
#define RIGHT_ENC_CHB


