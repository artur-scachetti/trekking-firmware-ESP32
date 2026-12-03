#pragma once

#include "../define.hpp"

static_assert(sizeof(float) == 4, "float precisa ter 32 bits (IEEE 754)");

namespace i2c_prototype {

    constexpr uint16_t esp32Addr   = 0x42;
    constexpr uint16_t mpu6050Addr = 0x68;

    enum class Reg : uint8_t {

        identifier = 0x00,
        status     = 0x01,
        command    = 0x10,
    };

    struct __attribute__((packed)) StatusPacket {

        uint8_t  reg;
        uint8_t  seq;
        uint16_t flags;

        float enc_left;
        float enc_right;
        float servo_angle;

        uint8_t crc8;
    };
    static_assert(sizeof(StatusPacket) <= 32, "corrigir tamanho da struct, deve conter max de 32 bytes");

    struct __attribute__((packed)) CommandPacket {

        uint8_t reg;
        uint8_t mode;

        float target_left;
        float target_right;
        float target_servo;

        uint8_t crc8;
    };
    static_assert(sizeof(CommandPacket) <= 32, "corrigir tamanho da struct, deve conter max de 32 bytes");

    constexpr size_t maxRxBytes = std::max({

        sizeof(uint8_t),
        sizeof(CommandPacket)
    });
    static_assert(maxRxBytes <= 32, "corrigir pacote Rx, deve conter max de 32 bytes");

    inline uint8_t crc8(const uint8_t* data, size_t len) {

        uint8_t crc = 0x00;

        for (size_t i = 0; i < len; ++i) {

            crc ^= data[i];

            for (int b = 0; b < 8; ++b) {

                crc = (crc & 0x80) ? static_cast<uint8_t>((crc << 1) ^ 0x07)
                                   : static_cast<uint8_t>(crc << 1);
            }
        }

        return crc;
    }

}