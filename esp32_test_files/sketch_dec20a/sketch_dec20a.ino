#include "driver/twai.h"

// Adjacent, safe GPIOs on the EN / VP / VN / VIN side of classic ESP32 DevKits
#define CAN_TX_PIN GPIO_NUM_25
#define CAN_RX_PIN GPIO_NUM_26

uint8_t expected_val = 0;
bool first_frame = true;

void setup() {
  Serial.begin(9600);
  delay(500);

  twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(CAN_TX_PIN, CAN_RX_PIN, TWAI_MODE_NORMAL);
  twai_timing_config_t  t_config = TWAI_TIMING_CONFIG_500KBITS();
  twai_filter_config_t  f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

  if (twai_driver_install(&g_config, &t_config, &f_config) != ESP_OK) {
    Serial.println("ERROR: TWAI driver install failed");
    while (1);
  }
  if (twai_start() != ESP_OK) {
    Serial.println("ERROR: TWAI start failed");
    while (1);
  }

  Serial.println("ESP32 CAN RX ready at 500 kbps (TX=25, RX=26). Waiting for STM32...");
}

void loop() {
  twai_message_t msg;

  if (twai_receive(&msg, pdMS_TO_TICKS(1000)) == ESP_OK) {
    if (msg.data_length_code >= 1) {
      uint8_t val = msg.data[0];

      if (!first_frame && val != expected_val) {
        Serial.printf("  [!] Dropped frame(s): expected %u, got %u\n", expected_val, val);
      }
      first_frame = false;
      expected_val = val + 1;

      Serial.printf("ID: 0x%03lX | DLC: %d | a = %u\n",
                    msg.identifier, msg.data_length_code, val);
    }
  } else {
    twai_status_info_t status;
    twai_get_status_info(&status);
    Serial.printf("No frame... | State: %d | RX Err: %lu | Bus Err: %lu\n",
                  status.state, status.rx_error_counter, status.bus_error_count);
  }
}