#include "microphone.h"
#include "pinConfiguration.h"

// Microphone implementation using ESP32 I2S RX.

Microphone::Microphone() {}

void Microphone::begin() 
{
    initI2S();
    Serial.println("I2S Microphone initialized");
}

void Microphone::initI2S() {
    // Configure I2S peripheral for mono microphone input.
    i2s_config_t i2s_config = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
        .sample_rate = SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
        .communication_format = I2S_COMM_FORMAT_I2S_MSB,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = 4,
        .dma_buf_len = 256,
        .use_apll = false,
        .tx_desc_auto_clear = false,
        .fixed_mclk = 0
    };

    i2s_pin_config_t pin_config = {
        .bck_io_num = MIC_PIN_SCK,
        .ws_io_num = MIC_PIN_WS,
        .data_out_num = -1,
        .data_in_num = MIC_PIN_SD
    };

    i2s_driver_install(I2S_NUM, &i2s_config, 0, NULL);
    i2s_set_pin(I2S_NUM, &pin_config);
}

int Microphone::readAverage() {
    int16_t i2s_data[BUFFER_SIZE];
    size_t bytes_read = 0;

    // Read raw audio data
    i2s_read(I2S_NUM, &i2s_data, sizeof(i2s_data), &bytes_read, portMAX_DELAY);

    // Compute simple average amplitude
    long sum = 0;
    for (int i = 0; i < bytes_read / 2; i++) {
        sum += abs(i2s_data[i]);
    }
    long avg = sum / (bytes_read / 2);

    return avg;
}