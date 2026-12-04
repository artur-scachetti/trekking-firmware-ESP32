#include "../../include/components/motor.hpp"

static const char *MOTOR_TAG = "MOTOR";


Motor::Motor(const MotorPinout& pinout, const MotorPhysics& physics) 
            : pinout_(pinout),
            
              physics_(physics),

              hbridge_({pinout.motor_input_1, 
                        pinout.motor_input_2, 
                        pinout.motor_pwm,
                        pinout.motor_standby,
                        pinout.ledc_channel, 
                        pinout.ledc_timer}),

              encoder_({pinout.chan_code,
                        pinout.encoder_chan_a, 
                        pinout.encoder_chan_b})  {}


esp_err_t Motor::init_motor() {

    esp_err_t ret = hbridge_.init_hbridge();
    if(ret != ESP_OK) {
        ESP_LOGW(MOTOR_TAG, "Erro na inicialização da Ponte H");
        return ret;
    }

    encoder_handler_ = encoder_.init_encoder();
    if (encoder_handler_ == NULL) {
        ESP_LOGE(MOTOR_TAG, "Erro ao inicializar o handler do encoder");
        return ESP_FAIL;
    }
    
    return ESP_OK;
}

esp_err_t Motor::set_pwm(float pwm) {

    return hbridge_.update_motor(pwm);
}

int Motor::get_position() {
    
    return encoder_.get_encoder_position(encoder_handler_);
}

//velocidade em radianos / segundo
esp_err_t Motor::motor_apply_speed(float rads) {

    //teste de consistência
    if (isnan(rads) || isinf(rads)) {

        ESP_LOGW(MOTOR_TAG, "Velocidade inválida (NAN ou infinita)");
        rads = 0.0f;
    }

    if (rads > physics_.max_rad_s) 
        rads = physics_.max_rad_s;

    if (rads < -physics_.max_rad_s) 
        rads = -physics_.max_rad_s;

    float target_pwm = 0.0f;

    if (fabs(rads) > 0.01f) {

        float max_duty = (float)HBridgeConfig::MAX_DUTY;

        target_pwm = (fabs(rads) / physics_.max_rad_s) * (max_duty - physics_.min_pwm_start) + physics_.min_pwm_start;

    }

    if (rads < 0.0f)
        target_pwm = -target_pwm;

    return hbridge_.update_motor(target_pwm);

}