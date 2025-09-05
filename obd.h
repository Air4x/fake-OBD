#ifndef OBD_H
#define OBD_H
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
// Query to support
//     01005: state of lights
//     01006: toggle lights
//     01007: start limit speed
//     10xxx: set limit speed to xxx
//     01008: stop limit speed
//     01009: get speed
//     01010: get fuel type
//     11xxx: current speed

// Responses
//     11xxx: current speed
//     12012: fuel type -> Bifuel running LPG

// Buffer to see if the lights are on
static int lights_state = 0;

// Buffer for the speed limit
static long speed_limit = INT_MAX;


//void obd_get_speed(void);
//void obd_get_fuel_system_status(int fd);
void obd_get_fuel_type(int fd);
void obd_light_state(int fd);
void obd_set_speed_limit(int fd);

#endif //OBD_H
