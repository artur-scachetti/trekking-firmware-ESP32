#include "../include/tests/test_motor.hpp"

static const char *SINGLE_MOTOR_TAG = "SINGLE MOTOR TEST";
static const char *BOTH_MOTORS_TAG = "BOTH MOTORS TEST";
static const char *PWM_MOTOR_TAG = "PWM_MOTOR_TEST";

// Tolerância para ignorar ruídos/vibração do encoder (mínimo de ticks para considerar movimento)
const int TICK_TOLERANCE = 10; 

void single_motor_test(MotorPinout& motor_pinout, MotorPhysics& motor_physics, float pwm) {

    Motor motor(motor_pinout, motor_physics);

    if (motor.init_motor() != ESP_OK) {

        ESP_LOGE(SINGLE_MOTOR_TAG, "Falha no init do motor %c.", motor_pinout.motor_code);
        return;
    }

    int initial_ticks, final_ticks;

    // ================================ TESTES COM FUNÇÕES BASE ================================ 
    ESP_LOGI(SINGLE_MOTOR_TAG, "--- Teste PWM Positivo do motor %c ---", motor_pinout.motor_code);

    initial_ticks = motor.get_position();
    motor.set_pwm(pwm);

    vTaskDelay(pdMS_TO_TICKS(2000));

    final_ticks = motor.get_position();
    motor.set_pwm(0);

    if (final_ticks > initial_ticks + TICK_TOLERANCE) {

        ESP_LOGI(SINGLE_MOTOR_TAG, "SUCESSO: Motor avançou (Delta: +%d ticks)", final_ticks - initial_ticks);
    }  
    else {

        ESP_LOGE(SINGLE_MOTOR_TAG, "FALHA: Motor não avançou ou encoder invertido! (Delta: %d)", final_ticks - initial_ticks);
    }
    vTaskDelay(pdMS_TO_TICKS(1000)); // Pausa antes de inverter

    ESP_LOGI(SINGLE_MOTOR_TAG, "--- Teste PWM Negativo do motor %c ---", motor_pinout.motor_code);

    initial_ticks = motor.get_position();
    motor.set_pwm(-pwm);

    vTaskDelay(pdMS_TO_TICKS(2000));

    final_ticks = motor.get_position();
    motor.set_pwm(0);

    if (final_ticks < initial_ticks - TICK_TOLERANCE) {

        ESP_LOGI(SINGLE_MOTOR_TAG, "SUCESSO: Motor recuou (Delta: %d ticks)", final_ticks - initial_ticks);
    }
    else {

        ESP_LOGE(SINGLE_MOTOR_TAG, "FALHA: Motor não recuou ou encoder invertido! (Delta: %d)", final_ticks - initial_ticks);
    }
    vTaskDelay(pdMS_TO_TICKS(1000));

    // ================================ TESTES COM FUNÇÕES DA CLASSE ================================ 
    ESP_LOGI(SINGLE_MOTOR_TAG, "--- Teste Cinemático Positivo do motor %c ---", motor_pinout.motor_code);

    initial_ticks = motor.get_position();

    for(int i = 0; i < 40; i++) { // 40 * 50ms = 2 segundos

        motor.motor_apply_speed(motor_physics.max_rad_s * 0.5f);
        vTaskDelay(pdMS_TO_TICKS(50));
    }

    final_ticks = motor.get_position();
    motor.motor_apply_speed(0);

    if (final_ticks > initial_ticks + TICK_TOLERANCE) {

        ESP_LOGI(SINGLE_MOTOR_TAG, "SUCESSO: Cinemática avançou (Delta: +%d ticks)", final_ticks - initial_ticks);
    } 
    else {

        ESP_LOGE(SINGLE_MOTOR_TAG, "FALHA: Cinemática não avançou! (Delta: %d)", final_ticks - initial_ticks);
    }
    vTaskDelay(pdMS_TO_TICKS(1000));

    ESP_LOGI(SINGLE_MOTOR_TAG, "--- Teste Cinemático Negativo do motor %c ---", motor_pinout.motor_code);

    initial_ticks = motor.get_position();

    for(int i = 0; i < 40; i++) {

        motor.motor_apply_speed(-motor_physics.max_rad_s * 0.5f);
        vTaskDelay(pdMS_TO_TICKS(50));
    }

    final_ticks = motor.get_position();
    motor.motor_apply_speed(0);

    if (final_ticks < initial_ticks - TICK_TOLERANCE) {

        ESP_LOGI(SINGLE_MOTOR_TAG, "SUCESSO: Cinemática recuou (Delta: %d ticks)", final_ticks - initial_ticks);
    } 
    else {

        ESP_LOGE(SINGLE_MOTOR_TAG, "FALHA: Cinemática não recuou! (Delta: %d)", final_ticks - initial_ticks);
    }
}

void both_motors_test(MotorPinout& left_motor_pinout, MotorPinout& right_motor_pinout, 
                      MotorPhysics& left_motor_physics, MotorPhysics& right_motor_physics,
                      float left_pwm, float right_pwm) {

    Motor left_motor(left_motor_pinout, left_motor_physics);
    Motor right_motor(right_motor_pinout, right_motor_physics);

    if (left_motor.init_motor() != ESP_OK || right_motor.init_motor() != ESP_OK) {

        ESP_LOGE(BOTH_MOTORS_TAG, "Falha no init de um ou ambos os motores.");
        return;
    }

    int l_init, r_init, l_final, r_final;

    // ================================ TESTES DE AVANÇO MÚLTIPLO ================================ 
    ESP_LOGI(BOTH_MOTORS_TAG, "--- Teste de Avanço Sincronizado (PWM) ---");

    l_init = left_motor.get_position();
    r_init = right_motor.get_position();
    
    left_motor.set_pwm(left_pwm);
    right_motor.set_pwm(right_pwm);
    vTaskDelay(pdMS_TO_TICKS(2500));
    
    l_final = left_motor.get_position();
    r_final = right_motor.get_position();
    
    left_motor.set_pwm(0);
    right_motor.set_pwm(0);

    if (l_final > l_init + TICK_TOLERANCE && r_final > r_init + TICK_TOLERANCE) {

        ESP_LOGI(BOTH_MOTORS_TAG, "SUCESSO: Ambos avançaram. (L: +%d, R: +%d)", l_final - l_init, r_final - r_init);
    } 
    else {

        ESP_LOGE(BOTH_MOTORS_TAG, "FALHA: Inconsistência no avanço. (L: %d, R: %d)", l_final - l_init, r_final - r_init);
    }
    vTaskDelay(pdMS_TO_TICKS(1000));

    // ================================ TESTES DE RECUO MÚLTIPLO ================================ 
    ESP_LOGI(BOTH_MOTORS_TAG, "--- Teste de Recuo Sincronizado (Cinemática) ---");

    l_init = left_motor.get_position();
    r_init = right_motor.get_position();

    for(int i = 0; i < 50; i++) { // 2.5 segundos

        left_motor.motor_apply_speed(-left_motor_physics.max_rad_s * 0.5f);
        right_motor.motor_apply_speed(-right_motor_physics.max_rad_s * 0.5f);
        vTaskDelay(pdMS_TO_TICKS(50));
    }

    l_final = left_motor.get_position();
    r_final = right_motor.get_position();

    left_motor.motor_apply_speed(0);
    right_motor.motor_apply_speed(0);

    if (l_final < l_init - TICK_TOLERANCE && r_final < r_init - TICK_TOLERANCE) {

        ESP_LOGI(BOTH_MOTORS_TAG, "SUCESSO: Ambos recuaram. (L: %d, R: %d)", l_final - l_init, r_final - r_init);
    } 
    else {

        ESP_LOGE(BOTH_MOTORS_TAG, "FALHA: Inconsistência no recuo. (L: %d, R: %d)", l_final - l_init, r_final - r_init);
    }
}

void pwm_motor_test(MotorPinout& left_motor_pinout, MotorPinout& right_motor_pinout, 
                        MotorPhysics& left_motor_physics, MotorPhysics& right_motor_physics,
                        float max_rads) {

    Motor left_motor(left_motor_pinout, left_motor_physics);
    Motor right_motor(right_motor_pinout, right_motor_physics);

    if (left_motor.init_motor() != ESP_OK || right_motor.init_motor() != ESP_OK) return;

    int l_init, r_init, l_final, r_final;

    ESP_LOGI(PWM_MOTOR_TAG, "--- Varredura Cinemática Positiva (Frente) ---");

    l_init = left_motor.get_position();
    r_init = right_motor.get_position();

    // Acelera frente
    for(int i = 0; i < max_rads; i++) {

        left_motor.motor_apply_speed(i); 
        right_motor.motor_apply_speed(i); 

        ESP_LOGI(PWM_MOTOR_TAG, "Encoders L/R: %d / %d ticks", left_motor.get_position(), right_motor.get_position());
        vTaskDelay(pdMS_TO_TICKS(25));
    }
    
    // Desacelera frente
    for(int i = max_rads; i > 0; i--) {

        left_motor.motor_apply_speed(i); 
        right_motor.motor_apply_speed(i);

        ESP_LOGI(PWM_MOTOR_TAG, "Encoders L/R: %d / %d ticks", left_motor.get_position(), right_motor.get_position());
        vTaskDelay(pdMS_TO_TICKS(25));
    }

    l_final = left_motor.get_position();
    r_final = right_motor.get_position();

    if (l_final > l_init + TICK_TOLERANCE && r_final > r_init + TICK_TOLERANCE) {

        ESP_LOGI(PWM_MOTOR_TAG, "SUCESSO: Varredura Positiva. (Delta L: +%d, R: +%d)", l_final - l_init, r_final - r_init);
    } 
    else {

        ESP_LOGE(PWM_MOTOR_TAG, "FALHA: Varredura Positiva. (Delta L: %d, R: %d)", l_final - l_init, r_final - r_init);
    }
    vTaskDelay(pdMS_TO_TICKS(1000));

    ESP_LOGI(PWM_MOTOR_TAG, "--- Varredura Cinemática Negativa (Trás) ---");

    l_init = left_motor.get_position();
    r_init = right_motor.get_position();

    // Acelera trás
    for(int i = 0; i > -max_rads; i--) {

        left_motor.motor_apply_speed(i); 
        right_motor.motor_apply_speed(i); 

        ESP_LOGI(PWM_MOTOR_TAG, "Encoders L/R: %d / %d ticks", left_motor.get_position(), right_motor.get_position());
        vTaskDelay(pdMS_TO_TICKS(25));
    }
    
    // Desacelera trás
    for(int i = -max_rads; i < 0; i++) {

        left_motor.motor_apply_speed(i); 
        right_motor.motor_apply_speed(i);

        ESP_LOGI(PWM_MOTOR_TAG, "Encoders L/R: %d / %d ticks", left_motor.get_position(), right_motor.get_position());
        vTaskDelay(pdMS_TO_TICKS(25));
    }

    l_final = left_motor.get_position();
    r_final = right_motor.get_position();

    if (l_final < l_init - TICK_TOLERANCE && r_final < r_init - TICK_TOLERANCE) {

        ESP_LOGI(PWM_MOTOR_TAG, "SUCESSO: Varredura Negativa. (Delta L: %d, R: %d)", l_final - l_init, r_final - r_init);
    } 
    else {

        ESP_LOGE(PWM_MOTOR_TAG, "FALHA: Varredura Negativa. (Delta L: %d, R: %d)", l_final - l_init, r_final - r_init);
    }
    
    left_motor.set_pwm(0);
    right_motor.set_pwm(0);

    return;
}

void complete_motor_test(MotorPinout& left_motor_pinout, MotorPinout& right_motor_pinout, 
                        MotorPhysics& left_motor_physics, MotorPhysics& right_motor_physics,
                        float pwm, float max_rads) {

    single_motor_test(left_motor_pinout, left_motor_physics, pwm);

    vTaskDelay(pdMS_TO_TICKS(1000));
    
    single_motor_test(right_motor_pinout, right_motor_physics, pwm);

    vTaskDelay(pdMS_TO_TICKS(1000));

    both_motors_test(left_motor_pinout, right_motor_pinout,
                     left_motor_physics, right_motor_physics,
                     pwm, pwm);

    vTaskDelay(pdMS_TO_TICKS(1000));
    
    pwm_motor_test(left_motor_pinout, right_motor_pinout,
                   left_motor_physics, right_motor_physics,
                   max_rads);

    return;
}
    