// Copyright © Stephen Irons 2026

#pragma once

#include "esphome.h"

inline bool m5s_audio_set_led(esphome::i2c::I2CDevice *device, uint8_t reg, float state, float max_out = 255.0f) {
    if (device == nullptr) {
        ESP_LOGE("m5s_audio", "LED write failed: null device for reg 0x%02X", reg);
        return false;
    }

    const float clamped = state < 0.0f ? 0.0f : (state > 1.0f ? 1.0f : state);
    const uint8_t value = static_cast<uint8_t>(clamped * max_out + 0.5f);
    const auto err = device->write_register(reg, &value, 1);
    if (err != esphome::i2c::ERROR_OK) {
        ESP_LOGE("m5s_audio", "LED write failed for reg 0x%02X: %d", reg, static_cast<int>(err));
        return false;
    }

    return true;
}
