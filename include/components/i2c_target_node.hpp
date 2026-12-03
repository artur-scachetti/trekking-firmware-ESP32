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

        struct DebugStats {

            uint32_t valid_commands       = 0;
            uint32_t status_requests      = 0;

            uint32_t crc_errors           = 0;
            uint32_t bad_length_errors    = 0;
            uint32_t invalid_float_errors = 0;
            uint32_t rx_queue_drops       = 0;
            uint32_t tx_buffer_errors     = 0;
        };

        explicit I2cTargetNode(const Config& config);
        ~I2cTargetNode();

        I2cTargetNode(const I2cTargetNode&) = delete;
        I2cTargetNode& operator=(const I2cTargetNode&) = delete;

        const Config& get_config() const { return config_; }

        esp_err_t i2c_target_init();

        void updateStatus(float left_rad_s, float right_rad_s, float servo_angle, uint16_t flags = 0);
        bool getLatestCommand(i2c_prototype::CommandPacket& out_cmd, int64_t* out_timestamp_us = nullptr);

        DebugStats getDebugStats() const;
        void logDebugStats() const;

    private:

        struct alignas(4) RxFrame {

            int64_t timestamp_us;
            uint8_t len;
            uint8_t data[i2c_prototype::maxRxBytes];
        };

        static bool IRAM_ATTR onReceiveIsr(i2c_slave_dev_handle_t channel,
                                           const i2c_slave_rx_done_event_data_t* edata,
                                           void* user_data);

        static void commTaskEntry(void* arg);

        void commLoop();
        void loadTxBuffer(const uint8_t* data, size_t len);

        Config config_;

        i2c_slave_dev_handle_t target_handle_    = nullptr;
        QueueHandle_t          rx_queue_         = nullptr;
        TaskHandle_t           comm_task_handle_ = nullptr;

        mutable portMUX_TYPE   state_mux_        = portMUX_INITIALIZER_UNLOCKED;

        i2c_prototype::StatusPacket  status_{};
        i2c_prototype::CommandPacket last_cmd_{};

        bool    has_new_cmd_           = false;
        int64_t last_cmd_timestamp_us_ = 0;

        volatile uint32_t isr_queue_drops_   = 0;
        volatile uint32_t isr_bad_len_count_ = 0;
        DebugStats        stats_{};
};