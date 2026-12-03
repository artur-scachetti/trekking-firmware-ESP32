#include <cmath>
#include <cstring>

#include "esp_log.h"
#include "esp_timer.h"

#include "../../include/define.hpp"
#include "../../include/components/i2c_general.hpp"
#include "../../include/components/i2c_target_node.hpp"

static const char* I2C_TAG = "I2C_TARGET_NODE";

I2cTargetNode::I2cTargetNode(const Config& config)
    : config_(config) {

}

I2cTargetNode::~I2cTargetNode() {

    if (target_handle_ != nullptr) {

        i2c_del_slave_device(target_handle_);
        target_handle_ = nullptr;
    }

    if (comm_task_handle_ != nullptr) {

        vTaskDelete(comm_task_handle_);
        comm_task_handle_ = nullptr;
    }

    if (rx_queue_ != nullptr) {

        vQueueDelete(rx_queue_);
        rx_queue_ = nullptr;
    }
}

esp_err_t I2cTargetNode::i2c_target_init() {

    if (target_handle_ != nullptr) {

        ESP_LOGW(I2C_TAG, "I2cTargetNode ja foi inicializado");
        return ESP_ERR_INVALID_STATE;
    }

    updateStatus(0.0f, 0.0f, 0.0f, 0);

    rx_queue_ = xQueueCreate(8, sizeof(RxFrame));
    if (rx_queue_ == nullptr) {

        ESP_LOGE(I2C_TAG, "Falha ao alocar rx_queue_");
        return ESP_ERR_NO_MEM;
    }

    i2c_slave_config_t target_cfg = {};

    target_cfg.i2c_port                     = config_.port;
    target_cfg.clk_source                   = I2C_CLK_SRC_DEFAULT;

    target_cfg.scl_io_num                   = config_.scl;
    target_cfg.sda_io_num                   = config_.sda;
    target_cfg.slave_addr                   = config_.addr;
    target_cfg.addr_bit_len                 = I2C_ADDR_BIT_LEN_7;

    target_cfg.send_buf_depth               = 32;
    target_cfg.receive_buf_depth            = 64;
    target_cfg.flags.enable_internal_pullup = false;

    esp_err_t err = i2c_new_slave_device(&target_cfg, &target_handle_);
    if (err != ESP_OK) {

        ESP_LOGE(I2C_TAG, "falha no i2c_new_slave_device: %s", esp_err_to_name(err));

        vQueueDelete(rx_queue_);
        rx_queue_ = nullptr;

        return err;
    }

    i2c_slave_event_callbacks_t cbs = {};

    cbs.on_receive = &I2cTargetNode::onReceiveIsr;
    cbs.on_request = nullptr;

    err = i2c_slave_register_event_callbacks(target_handle_, &cbs, this);
    if (err != ESP_OK) {

        ESP_LOGE(I2C_TAG, "falha ao registrar callbacks: %s", esp_err_to_name(err));

        i2c_del_slave_device(target_handle_);
        target_handle_ = nullptr;

        vQueueDelete(rx_queue_);
        rx_queue_ = nullptr;

        return err;
    }

    BaseType_t task_ok = xTaskCreatePinnedToCore(
        &I2cTargetNode::commTaskEntry,
        "i2c_target_comm",
        4096,
        this,
        configMAX_PRIORITIES - 2,
        &comm_task_handle_,
        1
    );

    if (task_ok != pdPASS) {

        ESP_LOGE(I2C_TAG, "falha ao criar task do i2c");

        i2c_del_slave_device(target_handle_);
        target_handle_ = nullptr;

        vQueueDelete(rx_queue_);
        rx_queue_ = nullptr;

        return ESP_ERR_NO_MEM;
    }

    ESP_LOGI(I2C_TAG, "i2c target pronto em 0x%02X (SDA=%d, SCL=%d)",
             config_.addr, config_.sda, config_.scl);

    return ESP_OK;
}

bool IRAM_ATTR I2cTargetNode::onReceiveIsr(i2c_slave_dev_handle_t,
                                           const i2c_slave_rx_done_event_data_t* evt,
                                           void* user_data) {

    auto* self = static_cast<I2cTargetNode*>(user_data);

    if (evt->length == 0 || evt->length > sizeof(RxFrame::data)) {

        self->isr_bad_len_count_ = self->isr_bad_len_count_ + 1;
        return false;
    }

    RxFrame frame{};

    frame.timestamp_us = esp_timer_get_time();
    frame.len          = static_cast<uint8_t>(evt->length);

    std::memcpy(frame.data, evt->buffer, frame.len);

    BaseType_t hp_woken = pdFALSE;

    if (xQueueSendFromISR(self->rx_queue_, &frame, &hp_woken) != pdTRUE) {

        self->isr_queue_drops_ = self->isr_queue_drops_ + 1;
    }

    return hp_woken == pdTRUE;
}

void I2cTargetNode::commTaskEntry(void* arg) {

    static_cast<I2cTargetNode*>(arg)->commLoop();
}

void I2cTargetNode::loadTxBuffer(const uint8_t* data, size_t len) {

    uint32_t written = 0;

    esp_err_t err = i2c_slave_write(target_handle_, data, static_cast<uint32_t>(len), &written, 0);

    if (err != ESP_OK || written != len) {

        taskENTER_CRITICAL(&state_mux_);
        stats_.tx_buffer_errors++;
        taskEXIT_CRITICAL(&state_mux_);

        ESP_LOGW(I2C_TAG, "buffer tx ocupado (gravados %lu/%u bytes)",
                 static_cast<unsigned long>(written), static_cast<unsigned>(len));
    }
}

void I2cTargetNode::commLoop() {

    RxFrame frame{};

    while (true) {

        if (xQueueReceive(rx_queue_, &frame, portMAX_DELAY) != pdTRUE) {

            continue;
        }

        auto reg = static_cast<i2c_prototype::Reg>(frame.data[0]);

        switch (reg) {

            case i2c_prototype::Reg::identifier: {

                const uint8_t resp[2] = {0xE3, 0x01};
                loadTxBuffer(resp, sizeof(resp));

                break;
            }

            case i2c_prototype::Reg::status: {

                i2c_prototype::StatusPacket snap{};

                taskENTER_CRITICAL(&state_mux_);
                snap = status_;
                stats_.status_requests++;
                taskEXIT_CRITICAL(&state_mux_);

                loadTxBuffer(reinterpret_cast<const uint8_t*>(&snap), sizeof(snap));

                break;
            }

            case i2c_prototype::Reg::command: {

                if (frame.len != sizeof(i2c_prototype::CommandPacket)) {

                    taskENTER_CRITICAL(&state_mux_);
                    stats_.bad_length_errors++;
                    taskEXIT_CRITICAL(&state_mux_);

                    break;
                }

                uint8_t expected = i2c_prototype::crc8(frame.data, frame.len - 1);

                if (expected != frame.data[frame.len - 1]) {

                    taskENTER_CRITICAL(&state_mux_);
                    stats_.crc_errors++;
                    taskEXIT_CRITICAL(&state_mux_);

                    break;
                }

                i2c_prototype::CommandPacket candidate{};
                std::memcpy(&candidate, frame.data, sizeof(candidate));

                if (!std::isfinite(candidate.target_left) ||
                    !std::isfinite(candidate.target_right) ||
                    !std::isfinite(candidate.target_servo)) {

                    taskENTER_CRITICAL(&state_mux_);
                    stats_.invalid_float_errors++;
                    taskEXIT_CRITICAL(&state_mux_);

                    break;
                }

                taskENTER_CRITICAL(&state_mux_);
                last_cmd_              = candidate;
                last_cmd_timestamp_us_ = frame.timestamp_us;
                has_new_cmd_           = true;
                stats_.valid_commands++;
                taskEXIT_CRITICAL(&state_mux_);

                break;
            }

            default:
                break;
        }
    }
}

void I2cTargetNode::updateStatus(float left_rad_s, float right_rad_s, float servo_angle, uint16_t flags) {

    taskENTER_CRITICAL(&state_mux_);

    status_.reg         = static_cast<uint8_t>(i2c_prototype::Reg::status);
    status_.seq         = static_cast<uint8_t>(status_.seq + 1);
    status_.flags       = flags;

    status_.enc_left    = left_rad_s;
    status_.enc_right   = right_rad_s;
    status_.servo_angle = servo_angle;

    status_.crc8        = i2c_prototype::crc8(reinterpret_cast<const uint8_t*>(&status_),
                                              sizeof(status_) - 1);

    taskEXIT_CRITICAL(&state_mux_);
}

bool I2cTargetNode::getLatestCommand(i2c_prototype::CommandPacket& out_cmd, int64_t* out_timestamp_us) {

    taskENTER_CRITICAL(&state_mux_);

    bool fresh = has_new_cmd_;

    if (fresh) {

        out_cmd      = last_cmd_;
        has_new_cmd_ = false;

        if (out_timestamp_us != nullptr) {

            *out_timestamp_us = last_cmd_timestamp_us_;
        }
    }

    taskEXIT_CRITICAL(&state_mux_);

    return fresh;
}

I2cTargetNode::DebugStats I2cTargetNode::getDebugStats() const {

    DebugStats snap{};

    taskENTER_CRITICAL(&state_mux_);
    snap = stats_;
    taskEXIT_CRITICAL(&state_mux_);

    snap.rx_queue_drops    = isr_queue_drops_;
    snap.bad_length_errors += isr_bad_len_count_;

    return snap;
}

void I2cTargetNode::logDebugStats() const {

    DebugStats s = getDebugStats();

    ESP_LOGI(I2C_TAG,
             "stats | cmd_ok=%lu status_req=%lu | err: crc=%lu len=%lu nan=%lu drop=%lu tx=%lu",
             static_cast<unsigned long>(s.valid_commands),
             static_cast<unsigned long>(s.status_requests),
             static_cast<unsigned long>(s.crc_errors),
             static_cast<unsigned long>(s.bad_length_errors),
             static_cast<unsigned long>(s.invalid_float_errors),
             static_cast<unsigned long>(s.rx_queue_drops),
             static_cast<unsigned long>(s.tx_buffer_errors));
}