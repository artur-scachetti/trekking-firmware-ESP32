#include "../include/tests/test_motor.hpp"

static const char *SINGLE_MOTOR_TAG = "SINGLE MOTOR TEST";
static const char *BOTH_MOTORS_TAG = "BOTH MOTORS TEST";
static const char *PWM_MOTOR_TAG = "PWM_MOTOR_TEST";

void single_motor_test(MotorPinout& motor_pinout, MotorPhysics& motor_physics, float pwm) {

    Motor motor(motor_pinout, motor_physics);

    if (motor.init_motor() != ESP_OK) {
        ESP_LOGE(SINGLE_MOTOR_TAG, "Falha no init dos motores.");
        return;
    }

    // ================================ TESTES COM FUNÇÕES BASES ================================ 

    ESP_LOGI(SINGLE_MOTOR_TAG, "Iniciando teste com funções bases do motor %c (0/2)", motor_pinout.motor_code);
    vTaskDelay(pdMS_TO_TICKS(500));

    motor.set_pwm(pwm);
    int ticks = motor.get_position();
    ESP_LOGI(SINGLE_MOTOR_TAG, "Medida encoder: %d ticks", ticks);

    vTaskDelay(pdMS_TO_TICKS(5000));
    motor.set_pwm(0);

    ESP_LOGI(SINGLE_MOTOR_TAG, "Teste com funções bases do motor %c (1/2)", motor_pinout.motor_code);
    vTaskDelay(pdMS_TO_TICKS(500));

    motor.set_pwm(-pwm);
    ticks = motor.get_position();
    ESP_LOGI(SINGLE_MOTOR_TAG, "Medida encoder: %d ticks", ticks);

    vTaskDelay(pdMS_TO_TICKS(5000));
    motor.set_pwm(0);

    ESP_LOGI(SINGLE_MOTOR_TAG, "Teste com funções bases do motor %c (2/2)", motor_pinout.motor_code);
    vTaskDelay(pdMS_TO_TICKS(500));

    // ================================ TESTES COM FUNÇÕES DA CLASSE MOTOR ================================ 

    ESP_LOGI(SINGLE_MOTOR_TAG, "Iniciando teste com função de classes do motor %c (0/2)", motor_pinout.motor_code);
    vTaskDelay(pdMS_TO_TICKS(500));

    for(int i = 0; i < 100; i++) {
        motor.motor_apply_speed(50); 
        ticks = motor.get_position();
        ESP_LOGI(SINGLE_MOTOR_TAG, "Medida encoder: %d ticks", ticks);

        vTaskDelay(pdMS_TO_TICKS(50));
    }
    
    motor.set_pwm(0);

    ESP_LOGI(SINGLE_MOTOR_TAG, "Teste com função de classes do motor %c (1/2)", motor_pinout.motor_code);
    vTaskDelay(pdMS_TO_TICKS(500));

    for(int i = 0; i < 100; i++) {
        motor.motor_apply_speed(-50);
        ticks = motor.get_position();
        ESP_LOGI(SINGLE_MOTOR_TAG, "Medida encoder: %d ticks", ticks);

        vTaskDelay(pdMS_TO_TICKS(50));
    }

    motor.set_pwm(0);

    ESP_LOGI(SINGLE_MOTOR_TAG, "Teste com função de classes do motor %c (2/2)", motor_pinout.motor_code);
    vTaskDelay(pdMS_TO_TICKS(500));

}

void both_motors_test(MotorPinout& left_motor_pinout, MotorPinout& right_motor_pinout) {

    return;
}

void pwm_motor_test(MotorPinout& left_motor_pinout, MotorPinout& right_motor_pinout) {

    return;
}

    