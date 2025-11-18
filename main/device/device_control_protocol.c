#include "device_control_protocol.h"
#include "esp_timer.h"
#include <string.h>

static uint8_t calculate_checksum(const uint8_t *data, size_t len)
{
    uint8_t sum = 0;
    for (size_t i = 0; i < len; i++) {
        sum += data[i];
    }
    return sum;
}

void control_packet_init(control_packet_t *packet)
{
    if (packet == NULL) return;
    memset(packet, 0, sizeof(control_packet_t));
}

void control_packet_set_type(control_packet_t *packet, uint8_t type)
{
    if (packet == NULL) return;
    packet->packet_type = type;
}

void control_packet_set_data(control_packet_t *packet,
                             float lin_x, float ang_z,
                             float pitch, float roll, float yaw)
{
    if (packet == NULL) return;
    
    packet->linear_velocity_x = lin_x;
    packet->angular_velocity_z = ang_z;
    packet->pitch = pitch;
    packet->roll = roll;
    packet->yaw = yaw;
}

void control_packet_set_mode(control_packet_t *packet, uint8_t mode)
{
    if (packet == NULL) return;
    packet->mode = mode;
}

void control_packet_set_state(control_packet_t *packet, uint8_t state)
{
    if (packet == NULL) return;
    packet->state = state;
}

void control_packet_update_timestamp(control_packet_t *packet)
{
    if (packet == NULL) return;
    packet->timestamp = (uint32_t)(esp_timer_get_time() / 1000);
}

void control_packet_increment_sequence(control_packet_t *packet)
{
    if (packet == NULL) return;
    packet->sequence++;
}

void control_packet_calculate_checksum(control_packet_t *packet)
{
    if (packet == NULL) return;
    packet->checksum = calculate_checksum((uint8_t*)packet, sizeof(control_packet_t) - 1);
}

bool control_packet_verify_checksum(const control_packet_t *packet)
{
    if (packet == NULL) return false;
    
    uint8_t calculated = calculate_checksum((uint8_t*)packet, sizeof(control_packet_t) - 1);
    return (calculated == packet->checksum);
}
