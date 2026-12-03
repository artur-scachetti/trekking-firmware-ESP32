#pragma once

#include "../define.hpp"
#include "i2c_general.hpp"

class I2cTargetNode {

    public:

        struct Config {

            i2c_port_num_t port = I2C_NUM_0;

            gpio_num_t     sda  = GPIO_NUM_21;
            gpio_num_t     scl  = GPIO_NUM_22;

            uint16_t       addr = i2c_prototype::esp32Addr;

        };
        
        explicit I2cTargetNode(const Config& config);
        ~I2cTargetNode();

        I2cTargetNode(const I2cTargetNode&) = delete;
        I2cTargetNode& operator=(const I2cTargetNode&) = delete;

        const Config& get_config() const {return config_; }

        esp_err_t I2cTargetNode::i2c_target_init(const Config& config);
        
        void I2cTargetNode::commTaskEntry(void* arg);
        void I2cTargetNode::commLoop();

    private:

        struct alignas(4) RxFrame {

            uint64_t timestamp_us;
            uint8_t len;
            uint8_t data[i2c_prototype::maxRxBytes];
        };

        static bool IRAM_ATTR onReceiveIsr(i2c_slave_dev_handle_t channel,
                                           const i2c_slave_rx_done_event_data_t* edata,
                                           void* user_data);

        Config config_;

        i2c_slave_dev_handle_t target_handle_ = nullptr;
        
        QueueHandle_t          rx_queue_      = nullptr;
        portMUX_TYPE           state_mux_     = portMUX_INITIALIZER_UNLOCKED;

        i2c_prototype::StatusPacket  status_{};
        i2c_prototype::CommandPacket last_cmd_{};
        bool                         has_new_cmd_ = false;

        SemaphoreHandle_t            rx_done_sem_ = nullptr;

};