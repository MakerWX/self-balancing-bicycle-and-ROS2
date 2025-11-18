#ifndef _DEVICE_TCP_TRANSCEIVER_H_
#define _DEVICE_TCP_TRANSCEIVER_H_

#include "esp_err.h"
#include "device_control_protocol.h"
#include <stdint.h>
#include <stdbool.h>

typedef void (*tcp_status_generator_t)(control_packet_t *packet);

typedef void (*tcp_command_callback_t)(const control_packet_t *packet);

typedef struct {
    int server_socket;
    int client_socket;
    int server_port;
    uint32_t send_interval_ms;
    tcp_status_generator_t status_gen;
    tcp_command_callback_t cmd_callback;
    bool is_running;
    bool client_connected;
} tcp_transceiver_t;

esp_err_t tcp_transceiver_init(tcp_transceiver_t *trans, int port);

esp_err_t tcp_transceiver_set_status_generator(tcp_transceiver_t *trans, 
                                               tcp_status_generator_t generator);

esp_err_t tcp_transceiver_set_rx_callback(tcp_transceiver_t *trans, 
                                         tcp_command_callback_t callback);

esp_err_t tcp_transceiver_set_send_interval(tcp_transceiver_t *trans, 
                                           uint32_t interval_ms);

esp_err_t tcp_transceiver_start(tcp_transceiver_t *trans);

void tcp_transceiver_stop(tcp_transceiver_t *trans);

bool tcp_transceiver_is_connected(tcp_transceiver_t *trans);

#endif
