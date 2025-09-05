#include "obd.h"
/* void obd_get_speed(void) { */
/*   char buf[4]; */
/*   memset(buf, '0', 3); */
/*   buf[4] = '\0'; */
/*   int speed = rand() %(151); */ 
  
/*   char msg[5]; */
/*   memset(msg, 0, 5); */
/*   msg[0] = '1'; */
/*   msg[1] = '1'; */
/*   strcat(msg[2], buf); */
/* #if DEBUG */
/*   printf("[DEBUG] Writing message:\n"); */
/* #endif */
  
  
/* } */

/* void obd_get_fuel_system_status(void) { */
/*   // 12 	Bifuel running LPG */
/* #if DEBUG */
/*   printf("[DEBUG] Writing message: 01012\n"); */
/* #endif   */
/*   write(fd, "12012", 5); */
/* } */

void obd_get_fuel_type(int fd) {
  // 12 	Bifuel running LPG
#if DEBUG
  printf("[DEBUG] Writing message: 01012\n");
#endif  
  write(fd, "12012", 5);
}

void obd_light_state(int fd){
  if(lights_state) {
#if DEBUG
    printf("[DEBUG] Writing message: 00001\n");
#endif
    write(fd, "00001", 5);
  } else {
#if DEBUG
    printf("[DEBUG] Writing message: 00000\n");
#endif
    write(fd, "00000", 5);
  }
}

void obd_set_speed_limit(int fd){
  // receive 01007
#if DEBUG
    printf("[DEBUG] Received request to set speed limit \n");
#endif
  // wait for the speed
    char buf[6];
    memset(buf, 0, 5);
    int n_bytes = read(fd, buf, 5);
    buf[6] = '\0';
    char* to_conv = buf + (5-2);
    speed_limit = strtol(to_conv, NULL, 10);
#if DEBUG
    printf("[DEBUG] New speed limit value %d\n", speed_limit);
#endif
    write(fd, "01008", 5);
}

