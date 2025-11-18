#include "device_tcp_transceiver.h"
#include "esp_log.h"
#include "lwip/sockets.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>

static const char *TAG = "TCP_TRANS";

static void tcp_server_task(void *pvParameters)
{
    tcp_transceiver_t *trans = (tcp_transceiver_t *)pvParameters;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    trans->server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (trans->server_socket < 0) {
        ESP_LOGE(TAG, "Failed to create socket");
        vTaskDelete(NULL);
        return;
    }
    
    int opt = 1;
    setsockopt(trans->server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(trans->server_port);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    
    if (bind(trans->server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        ESP_LOGE(TAG, "Failed to bind");
        close(trans->server_socket);
        vTaskDelete(NULL);
        return;
    }
    
    if (listen(trans->server_socket, 1) < 0) {
        ESP_LOGE(TAG, "Failed to listen");
        close(trans->server_socket);
        vTaskDelete(NULL);
        return;
    }
    
    ESP_LOGI(TAG, "TCP server listening on port %d", trans->server_port);
    
    while (trans->is_running) {
        if (!trans->client_connected) {
            ESP_LOGI(TAG, "Waiting for client connection...");
            trans->client_socket = accept(trans->server_socket, 
                                         (struct sockaddr *)&client_addr, 
                                         &client_addr_len);
            
            if (trans->client_socket < 0) {
                ESP_LOGE(TAG, "Accept failed");
                vTaskDelay(pdMS_TO_TICKS(1000));
                continue;
            }
            
            trans->client_connected = true;
            ESP_LOGI(TAG, "Client connected from %s:%d", 
                     inet_ntoa(client_addr.sin_addr), 
                     ntohs(client_addr.sin_port));
        } else {
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
    
    vTaskDelete(NULL);
}

static void tcp_send_task(void *pvParameters)
{
    tcp_transceiver_t *trans = (tcp_transceiver_t *)pvParameters;
    control_packet_t packet;
    
    ESP_LOGI(TAG, "TCP send task started");
    
    while (trans->is_running) {
        if (trans->client_connected && trans->status_gen != NULL) {
            trans->status_gen(&packet);
            
            int ret = send(trans->client_socket, &packet, sizeof(packet), 0);
            if (ret < 0) {
                ESP_LOGW(TAG, "Send failed, client disconnected");
                close(trans->client_socket);
                trans->client_connected = false;
            }
        }
        
        vTaskDelay(pdMS_TO_TICKS(trans->send_interval_ms));
    }
    
    vTaskDelete(NULL);
}

static void tcp_recv_task(void *pvParameters)
{
    tcp_transceiver_t *trans = (tcp_transceiver_t *)pvParameters;
    char recv_buffer[256];
    int len;
    
    ESP_LOGI(TAG, "TCP recv task started");
    
    while (trans->is_running) {
        if (trans->client_connected) {
            len = recv(trans->client_socket, recv_buffer, sizeof(recv_buffer), 0);
            
            if (len < 0) {
                ESP_LOGW(TAG, "Receive failed");
                close(trans->client_socket);
                trans->client_connected = false;
                continue;
            } else if (len == 0) {
                ESP_LOGI(TAG, "Client disconnected");
                close(trans->client_socket);
                trans->client_connected = false;
                continue;
            }
            
            if (len == sizeof(control_packet_t)) {
                control_packet_t *packet = (control_packet_t *)recv_buffer;
                
                if (control_packet_verify_checksum(packet)) {
                    if (trans->cmd_callback != NULL) {
                        trans->cmd_callback(packet);
                    }
                    ESP_LOGI(TAG, "Received valid packet, type=%d", packet->packet_type);
                } else {
                    ESP_LOGW(TAG, "Checksum verification failed");
                }
            } else {
                ESP_LOGW(TAG, "Invalid packet size: %d", len);
            }
        } else {
            vTaskDelay(pdMS_TO_TICKS(100));
        }
    }
    
    vTaskDelete(NULL);
}

esp_err_t tcp_transceiver_init(tcp_transceiver_t *trans, int port)
{
    if (trans == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    
    trans->server_socket = -1;
    trans->client_socket = -1;
    trans->server_port = port;
    trans->send_interval_ms = 50;
    trans->status_gen = NULL;
    trans->cmd_callback = NULL;
    trans->is_running = false;
    trans->client_connected = false;
    
    ESP_LOGI(TAG, "TCP transceiver initialized on port %d", port);
    return ESP_OK;
}

esp_err_t tcp_transceiver_set_status_generator(tcp_transceiver_t *trans, 
                                               tcp_status_generator_t generator)
{
    if (trans == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    trans->status_gen = generator;
    return ESP_OK;
}

esp_err_t tcp_transceiver_set_rx_callback(tcp_transceiver_t *trans, 
                                         tcp_command_callback_t callback)
{
    if (trans == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    trans->cmd_callback = callback;
    return ESP_OK;
}

esp_err_t tcp_transceiver_set_send_interval(tcp_transceiver_t *trans, 
                                           uint32_t interval_ms)
{
    if (trans == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    trans->send_interval_ms = interval_ms;
    return ESP_OK;
}

esp_err_t tcp_transceiver_start(tcp_transceiver_t *trans)
{
    if (trans == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    
    trans->is_running = true;
    
    xTaskCreate(tcp_server_task, "tcp_server", 4096, trans, 5, NULL);
    xTaskCreate(tcp_send_task, "tcp_send", 4096, trans, 5, NULL);
    xTaskCreate(tcp_recv_task, "tcp_recv", 4096, trans, 5, NULL);
    
    ESP_LOGI(TAG, "TCP transceiver started");
    return ESP_OK;
}

void tcp_transceiver_stop(tcp_transceiver_t *trans)
{
    if (trans == NULL) {
        return;
    }
    
    trans->is_running = false;
    
    if (trans->client_socket >= 0) {
        close(trans->client_socket);
    }
    if (trans->server_socket >= 0) {
        close(trans->server_socket);
    }
    
    ESP_LOGI(TAG, "TCP transceiver stopped");
}

bool tcp_transceiver_is_connected(tcp_transceiver_t *trans)
{
    if (trans == NULL) {
        return false;
    }
    return trans->client_connected;
}
