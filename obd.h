#ifndef OBD_H
#define OBD_H

// Definition of response_t, the type that encapsulate a
// response to a query
typedef uint8_t response_t[8];

// Definition of response_func_t, the type that encapsulate
// the function to create a response from a given query
typedef void (*response_func_t)(void);
static uint8_t query_buf[2];
static uint8_t response_buf[8];

void obd_pad_response() {
  memset(response_buf, 0xCC, sizeof(response_buf));
}

void obd_get_speed(void) {
  uint8_t speed = rand() %(150 - 0+1)+ 0;
  obd_pad_response();
  response_buf[0] = speed;
}

void obd_get_fuel_system_status(void) {
  // 12 	Bifuel running LPG
  uint8_t answers[6] = {0,1,2,4,8,16};
  int motor_1 = rand() % (5-0+1)+0;
  int motor_2 = rand() % (5-0+1)+0;
  obd_pad_response();
  response_buf[0] = answers[motor_1];
  response_buf[1] = answers[motor_2];
}

void obd_get_fuel_type(void) {
  // 12 	Bifuel running LPG
  obd_pad_response();
  response_buf[0] = 12;
}


static response_func_t service1[201] = {
  [12] = obd_get_speed,
  [3]  = obd_get_fuel_system_status,
  [51] = obd_get_fuel_type
};

#endif //OBD_H
