#include "speaker.h"
#include "pinConfiguration.h"
#include <math.h>

// Speaker implementation using I2S tone synthesis and melody task playback.

#define SAMPLE_RATE 44100

static volatile bool gMelodyPlaying = false;
static TaskHandle_t gMelodyTaskHandle = nullptr;
static volatile uint8_t gSpeakerVolumePercent = 80;

static void melodyTask(void *param) {
    // Loop melody while enabled; task exits cleanly when disabled.
    while (gMelodyPlaying) {
        speakerPlayMelody();
    }

    i2s_zero_dma_buffer(I2S_NUM_1);
    gMelodyTaskHandle = nullptr;
    vTaskDelete(NULL);
}

void speakerBegin() {
    i2s_config_t i2s_config = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
        .sample_rate = SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
        .communication_format = I2S_COMM_FORMAT_STAND_I2S,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = 8,
        .dma_buf_len = 64,
        .use_apll = false
    };

    i2s_pin_config_t pin_config = {
        .bck_io_num   = SPEAKER_BCLK_PIN,
        .ws_io_num    = SPEAKER_LRC_PIN,
        .data_out_num = SPEAKER_DIN_PIN,
        .data_in_num  = I2S_PIN_NO_CHANGE
    };

    i2s_driver_install(I2S_NUM_1, &i2s_config, 0, NULL);
    i2s_set_pin(I2S_NUM_1, &pin_config);
    i2s_zero_dma_buffer(I2S_NUM_1);

    Serial.println("Speaker I2S initialized");
}

void speakerPlayTone(float freqHz, int durationMs) {
    // Generate stereo sine wave samples at the configured sample rate.
    int totalSamples = (SAMPLE_RATE * durationMs) / 1000;
    int16_t sample[2]; // stereo: left + right
    size_t bytesWritten;

    for (int i = 0; i < totalSamples; i++) {
        float volumeScale = (float)gSpeakerVolumePercent / 100.0f;
        int16_t val = (int16_t)(16000.0f * volumeScale * sinf(2.0f * M_PI * freqHz * i / SAMPLE_RATE));
        sample[0] = val;
        sample[1] = val;
        i2s_write(I2S_NUM_1, sample, sizeof(sample), &bytesWritten, portMAX_DELAY);
    }

    i2s_zero_dma_buffer(I2S_NUM_1);
}

void speakerPlayMelody() {
    // Welcome to Crab Bot style chime sequence
    struct Note { float freq; int dur; };
    Note melody[] = {
        {523, 170}, {0, 40},   // Wel-
        {587, 170}, {0, 55},   // -come
        {659, 140}, {0, 40},   // to
        {523, 180}, {0, 45},   // crab
        {440, 220}, {0, 55},   // bot
        {698, 180}, {784, 230}, {659, 320}, // signature ending
    };

    int noteCount = sizeof(melody) / sizeof(melody[0]);
    for (int i = 0; i < noteCount; i++) {
        if (!gMelodyPlaying) {
            i2s_zero_dma_buffer(I2S_NUM_1);
            return;
        }
        speakerPlayTone(melody[i].freq, melody[i].dur);
        if (!gMelodyPlaying) {
            i2s_zero_dma_buffer(I2S_NUM_1);
            return;
        }
        vTaskDelay(50 / portTICK_PERIOD_MS); // short gap between notes
    }
}

void speakerStartMelody() {
    if (gMelodyPlaying) {
        return;
    }

    gMelodyPlaying = true;
    if (gMelodyTaskHandle == nullptr) {
        xTaskCreatePinnedToCore(melodyTask, "Speaker_Melody", 4096, NULL, 1, &gMelodyTaskHandle, 1);
    }
    Serial.println("Speaker melody started");
}

void speakerStopMelody() {
    if (!gMelodyPlaying) {
        return;
    }

    gMelodyPlaying = false;
    i2s_zero_dma_buffer(I2S_NUM_1);
    Serial.println("Speaker melody stopped");
}

void speakerToggleMelody() {
    if (gMelodyPlaying) {
        speakerStopMelody();
    } else {
        speakerStartMelody();
    }
}

bool speakerIsMelodyPlaying() {
    return gMelodyPlaying;
}

void speakerSetVolume(uint8_t percent) {
    if (percent > 100) {
        percent = 100;
    }
    gSpeakerVolumePercent = percent;
}

uint8_t speakerGetVolume() {
    return gSpeakerVolumePercent;
}
