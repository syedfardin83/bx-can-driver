#include <Arduino.h>
#include "driver/twai.h"

#define CAN_TX_PIN      GPIO_NUM_25  // Match your transceiver TXD wire
#define CAN_RX_PIN      GPIO_NUM_26  // Match your transceiver RXD wire
#define TX_INTERVAL_MS  500

static uint32_t counter = 100;

void setup() {
    Serial.begin(115200);

    twai_general_config_t g_config =
        TWAI_GENERAL_CONFIG_DEFAULT(CAN_TX_PIN, CAN_RX_PIN, TWAI_MODE_NORMAL);
    twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();
    twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

    if (twai_driver_install(&g_config, &t_config, &f_config) != ESP_OK) {
        Serial.println("TWAI install failed");
        while (true) delay(1000);
    }

    if (twai_start() != ESP_OK) {
        Serial.println("TWAI start failed");
        while (true) delay(1000);
    }

    Serial.println("TWAI started at 500 kbps (ID 0x000, starting from 100)");
}

void loop() {
    twai_message_t msg = {0};
    msg.identifier       = 0x000;  // Standard 11-bit ID = 0
    msg.extd             = 0;      // 0 = Standard (11-bit), 1 = Extended (29-bit)
    msg.rtr              = 0;      // 0 = Data frame
    msg.data_length_code = 4;      // 4 bytes (uint32_t, little-endian)

    msg.data[0] = (uint8_t)(counter & 0xFF);
    msg.data[1] = (uint8_t)((counter >> 8) & 0xFF);
    msg.data[2] = (uint8_t)((counter >> 16) & 0xFF);
    msg.data[3] = (uint8_t)((counter >> 24) & 0xFF);

    esp_err_t res = twai_transmit(&msg, pdMS_TO_TICKS(1000));
    if (res == ESP_OK) {
        Serial.printf("Queued ID=0x%03X  val=%lu\n",
                      (unsigned)msg.identifier, (unsigned long)counter);
        counter++;  // Only advance when queued successfully
    } else {
        Serial.printf("TX failed: %s\n", esp_err_to_name(res));
    }

    delay(TX_INTERVAL_MS);
}