#include "../../include/components/h_bridge.hpp"

static const char *H_BRIDGE_TAG = "H_BRIDGE";

esp_err_t init_hbridge(HBridgePinout* pinout) {

    ESP_LOGI(H_BRIDGE_TAG, "Inicializando pinout da Ponte H...");

    gpio_set_direction(pinout->motor_input_1, GPIO_MODE_OUTPUT);
    gpio_set_direction(pinout->motor_input_2, GPIO_MODE_OUTPUT);
    gpio_set_direction(pinout->motor_pwm, GPIO_MODE_OUTPUT);

    ledc_timer_config_t ledc_timer = {

        .speed_mode         = HBridgeConfig::LEDC_MODE,
        .duty_resolution    = HBridgeConfig::LEDC_DUTY_RES,
        .timer_num          = pinout->ledc_timer,
        .freq_hz            = HBridgeConfig::LEDC_FREQUENCY_HZ,
        .clk_cfg            = LEDC_AUTO_CLK

    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    ledc_channel_config_t ledc_channel = {

        .gpio_num       = pinout->motor_pwm,
        .speed_mode     = HBridgeConfig::LEDC_MODE,
        .channel        = pinout->ledc_channel,
        .intr_type      = LEDC_INTR_DISABLE,
        .timer_sel      = pinout->ledc_timer,
        .duty           = 0,
        .hpoint         = 0,
    
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));

    ESP_LOGI(H_BRIDGE_TAG, "Sucesso!");

    return ESP_OK;
}

static esp_err_t _set_forward(HBridgePinout* pinout){

    gpio_set_level(pinout->motor_input_1, HIGH);
    gpio_set_level(pinout->motor_input_2, LOW);

    return ESP_OK;
}

static esp_err_t _set_backward(HBridgePinout* pinout){

    gpio_set_level(pinout->motor_input_1, LOW);
    gpio_set_level(pinout->motor_input_2, HIGH);

    return ESP_OK;
}

esp_err_t update_motor(HBridgePinout* pinout, float pwm_f) {

    if(isnanf(pwm_f) || isinff(pwm_f)) {

        pwm_f = 0.0f;
        ESP_LOGE(H_BRIDGE_TAG, "PWM recebido como NAN ou Infinito");
    }

    if(pwm_f > HBridgeConfig::MAX_DUTY)
        pwm_f = HBridgeConfig::MAX_DUTY;

    else  if(pwm_f < HBridgeConfig::MIN_DUTY)
            pwm_f = HBridgeConfig::MIN_DUTY;
    
    uint32_t pwm = (uint32_t)(ceilf(pwm_f));
    
    esp_err_t ret;

    ret = ledc_set_duty(HBridgeConfig::LEDC_MODE, pinout->ledc_channel, 0);

    if(ret != ESP_OK) {
        ESP_LOGE(H_BRIDGE_TAG, "Erro em limpar o pwm antes da aplicação (set)");
        return ret;
    }

    ret = ledc_update_duty(HBridgeConfig::LEDC_MODE, pinout->ledc_channel);

    if(ret != ESP_OK) {
        ESP_LOGE(H_BRIDGE_TAG, "Erro em limpar o pwm antes da aplicação (update)");
        return ret;
    }

    if(pwm >= 0) _set_forward(pinout);
    else _set_backward(pinout);

    ret = ledc_set_duty(HBridgeConfig::LEDC_MODE, pinout->ledc_channel, pwm);

    if(ret != ESP_OK) {
        ESP_LOGE(H_BRIDGE_TAG, "Erro em aplicar o pwm (set)");
        return ret;
    }

    ret = ledc_update_duty(HBridgeConfig::LEDC_MODE, pinout->ledc_channel);
    
    if(ret != ESP_OK) {
        ESP_LOGE(H_BRIDGE_TAG, "Erro em aplicar o pwm (update)");
        return ret;
    }

    return ret;
}
