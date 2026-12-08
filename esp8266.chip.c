#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  pin_t pin_vcc;
  pin_t pin_ch_pd;
  pin_t pin_tx;
  pin_t pin_rx;
  uart_dev_t uart;
  timer_t resp_timer;
  char rx_buf[256];
  uint16_t rx_idx;
  char tx_buf[256];
  bool wifi_connected;
  bool tcp_connected;
  bool awaiting_payload;
  uint16_t expected_len;
  uint16_t received_len;
} chip_state_t;

static void schedule_response(chip_state_t *chip, const char *resp, uint32_t delay_us) {
  strncpy(chip->tx_buf, resp, sizeof(chip->tx_buf) - 1);
  chip->tx_buf[sizeof(chip->tx_buf) - 1] = '\0';
  timer_start(chip->resp_timer, delay_us, false);
}

static void on_timer(void *user_data) {
  chip_state_t *chip = (chip_state_t *)user_data;
  uart_write(chip->uart, (uint8_t *)chip->tx_buf, strlen(chip->tx_buf));
}

static void process_at_command(chip_state_t *chip, const char *cmd) {
  if (strcmp(cmd, "AT") == 0) {
    schedule_response(chip, "\r\nOK\r\n", 8000);
  } else if (strcmp(cmd, "AT+RST") == 0) {
    chip->wifi_connected = false;
    chip->tcp_connected = false;
    schedule_response(chip, "\r\nOK\r\n\r\nready\r\n", 15000);
  } else if (strncmp(cmd, "AT+CWMODE=", 10) == 0) {
    schedule_response(chip, "\r\nOK\r\n", 8000);
  } else if (strncmp(cmd, "AT+CWJAP=", 9) == 0) {
    chip->wifi_connected = true;
    schedule_response(chip, "\r\nWIFI CONNECTED\r\nWIFI GOT IP\r\n\r\nOK\r\n", 25000);
  } else if (strcmp(cmd, "AT+CIFSR") == 0) {
    if (chip->wifi_connected) {
      schedule_response(chip, "\r\n+CIFSR:STAIP,\"192.168.1.105\"\r\n+CIFSR:STAMAC,\"5c:cf:7f:8b:12:4a\"\r\n\r\nOK\r\n", 10000);
    } else {
      schedule_response(chip, "\r\n+CIFSR:STAIP,\"0.0.0.0\"\r\n\r\nOK\r\n", 10000);
    }
  } else if (strncmp(cmd, "AT+CIPSTART=", 12) == 0) {
    if (chip->wifi_connected) {
      chip->tcp_connected = true;
      schedule_response(chip, "\r\nCONNECT\r\n\r\nOK\r\n", 18000);
    } else {
      schedule_response(chip, "\r\nERROR\r\n", 8000);
    }
  } else if (strncmp(cmd, "AT+CIPSEND=", 11) == 0) {
    if (chip->tcp_connected) {
      chip->expected_len = (uint16_t)atoi(cmd + 11);
      chip->received_len = 0;
      chip->awaiting_payload = true;
      schedule_response(chip, "\r\nOK\r\n> ", 8000);
    } else {
      schedule_response(chip, "\r\nERROR\r\n", 8000);
    }
  } else if (strcmp(cmd, "AT+CIPCLOSE") == 0) {
    chip->tcp_connected = false;
    schedule_response(chip, "\r\nCLOSED\r\n\r\nOK\r\n", 8000);
  } else {
    schedule_response(chip, "\r\nOK\r\n", 8000);
  }
}

static void on_uart_rx_data(void *user_data, uint8_t byte) {
  chip_state_t *chip = (chip_state_t *)user_data;

  // Verificar alimentacion 3.3V y habilitacion CH_PD
  if (!pin_read(chip->pin_vcc) || !pin_read(chip->pin_ch_pd)) {
    return;
  }

  if (chip->awaiting_payload) {
    chip->received_len++;
    if (chip->received_len >= chip->expected_len) {
      chip->awaiting_payload = false;
      chip->tcp_connected = false;
      schedule_response(chip, "\r\nSEND OK\r\n\r\n+IPD,34:HTTP/1.1 200 OK\r\nACK_IP\r\nCLOSED\r\n", 22000);
    }
    return;
  }

  if (byte == '\r') return;
  if (byte == '\n') {
    chip->rx_buf[chip->rx_idx] = '\0';
    if (chip->rx_idx > 0) {
      process_at_command(chip, chip->rx_buf);
    }
    chip->rx_idx = 0;
  } else if (chip->rx_idx < sizeof(chip->rx_buf) - 1) {
    chip->rx_buf[chip->rx_idx++] = (char)byte;
  }
}

void chip_init(void) {
  chip_state_t *chip = malloc(sizeof(chip_state_t));
  memset(chip, 0, sizeof(chip_state_t));

  chip->pin_vcc = pin_init("VCC", INPUT);
  chip->pin_ch_pd = pin_init("CH_PD", INPUT);
  chip->pin_tx = pin_init("TX", OUTPUT);
  chip->pin_rx = pin_init("RX", INPUT);

  const timer_config_t timer_cfg = {
    .callback = on_timer,
    .user_data = chip,
  };
  chip->resp_timer = timer_init(&timer_cfg);

  const uart_config_t uart_cfg = {
    .tx = chip->pin_tx,
    .rx = chip->pin_rx,
    .baud_rate = 9600,
    .rx_data = on_uart_rx_data,
    .user_data = chip,
  };
  chip->uart = uart_init(&uart_cfg);
}