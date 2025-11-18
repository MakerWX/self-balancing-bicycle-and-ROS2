#ifndef _DEVICE_CONTROL_PROTOCOL_H_
#define _DEVICE_CONTROL_PROTOCOL_H_

#include <stdint.h>
#include <stdbool.h>

#define PACKET_TYPE_STATUS      0x01
#define PACKET_TYPE_COMMAND     0x02
#define PACKET_TYPE_MODE_SWITCH 0x03

#define MODE_MANUAL_CONTROL     0x01
#define MODE_ROS_CONTROL        0x02

#pragma pack(1)
typedef struct {
    uint8_t packet_type;
    uint32_t sequence;
    uint32_t timestamp;
    float linear_velocity_x;
    float angular_velocity_z;
    float pitch;
    float roll;
    float yaw;
    uint8_t mode;
    uint8_t state;
    uint8_t checksum;
} control_packet_t;
#pragma pack()

void control_packet_init(control_packet_t *packet);

void control_packet_set_type(control_packet_t *packet, uint8_t type);

void control_packet_set_data(control_packet_t *packet, 
                            float lin_x, float ang_z,
                            float pitch, float roll, float yaw);

void control_packet_set_mode(control_packet_t *packet, uint8_t mode);

void control_packet_set_state(control_packet_t *packet, uint8_t state);

void control_packet_update_timestamp(control_packet_t *packet);

void control_packet_increment_sequence(control_packet_t *packet);

void control_packet_calculate_checksum(control_packet_t *packet);

bool control_packet_verify_checksum(const control_packet_t *packet);

#endif
