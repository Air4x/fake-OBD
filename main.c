#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>

#include "obd.h"


void print_help(char* program_name){
  printf("Usage: %s <device>\n", program_name);
}

int main(int argc, char** argv) {
    struct termios tty;

    if(argc < 2) {
      fprintf(stderr, "Not enough arguments\nSee fake --help\n");
      exit(EXIT_FAILURE);
    }

    if(strcmp("--help", argv[1]) == 0){
      print_help(argv[0]);
      exit(EXIT_SUCCESS);
    }
    char* device = argv[1];
    int fd = open(device, O_RDWR | O_NOCTTY);
    if(fd == -1) {
      perror("[ERROR] open: impossible to open device\n");
      exit(EXIT_FAILURE);
    }

    if (tcgetattr(fd, &tty) != 0) {
        perror("tcgetattr");
        return 1;
    }
    // Setup the tty:
    //     Baudrate: 38400
    cfsetospeed(&tty, B38400);
    cfsetispeed(&tty, B38400);

    tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS8;     // 8-bit chars
    tty.c_iflag &= ~IGNBRK;                         // disable break processing
    tty.c_lflag = 0;                                // no signaling chars, no echo, no canonical
    tty.c_oflag = 0;                                // no remapping, no delays
    tty.c_cc[VMIN]  = 5;                            // read blocks
    tty.c_cc[VTIME] = 0;                            // 0.1s read timeout

    tty.c_iflag &= ~(IXON | IXOFF | IXANY);         // no XON/XOFF flow control
    tty.c_cflag |= (CLOCAL | CREAD);                // enable receiver
    tty.c_cflag &= ~(PARENB | PARODD);              // no parity
    tty.c_cflag &= ~CSTOPB;                         // 1 stop bit
    tty.c_cflag &= ~CRTSCTS;                        // no hardware flow control

    if (tcsetattr(fd, TCSANOW, &tty) != 0) {
        perror("tcsetattr");
        return 1;
    }

    printf("Reading from STM32...\n");


    // The real program:
    // An infinite loop that can recognize
    // the following query:
    //     01005: state of lights
    //     01006: toggle lights
    //     01007: start limit speed
    //     10xxx: set limit speed to xxx
    //     01008: stop limit speed
    //     01009: get speed
    //     11xxx: current speed
    char buf[10];
    while (true) {
        int n = read(fd, buf, 5);
	buf[n] = '\0';
	printf("%s\n", buf);
	if(strcmp("01005", buf) == 0){
	  printf("[DEBUG] Ricevuta rischiesta di stato abbaglianti\n");
	  obd_light_state(fd);
	}else if(strcmp("01006", buf) == 0) {
	  
	}
    }

    close(fd);
    return 0;
}
