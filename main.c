#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdint.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>
#include "obd.h"


volatile bool GO = true;


void print_help(char* program_name){
  printf("Usage: %s <device> <baudrate>\n", program_name);
}

int main(int argc, char *argv[]){
  int8_t buf[4069];
  memset(buf, 0, sizeof(buf));
  /* Initial control and parsing of arguments */
  if(argc < 2) {
    fprintf(stderr, "Not enough arguments\nSee fake --help\n");
    exit(EXIT_FAILURE);
  }

  // check for --help
  if(strcmp("--help", argv[1]) == 0){
    print_help(argv[0]);
    exit(EXIT_SUCCESS);
  }

  // parse baud rate
  errno = 0;
  uint64_t baud_rate = (uint64_t) strtol(argv[2], NULL, 0);
  if(errno == ERANGE) {
    fprintf(stderr, "[ERROR] Baud rate is not a number\n");
    exit(EXIT_FAILURE);
  }

  // parse the device and try to open it
  char* device = argv[1];
  int fd = open(device, O_RDWR | O_NOCTTY);
  if(fd == -1) {
    perror("[ERROR] open: impossible to open device\n");
    exit(EXIT_FAILURE);
  }

  // clear the query buffer
  memset(&query_buf, 0, 2);

  // clear the response buffer
  memset(&response_buf, 0, 8);
  
  /* Setting up the device (we treat is as a TTY in raw mode */
  // Saving old options from device
  struct termios oldtio, newtio;
  tcgetattr(fd, &oldtio);
  memset(&newtio, 0,sizeof(newtio));
  // Setting new options to setup a serial communication
  /*
    BAUDRATE: to set baud rate
    CRTSCTS:  to leave the control flow to the hardware
    CS8:      8bit, no parity, 1 bit stop (default for
    chibiOS)
    CLOCAL:   Local communication only
    CREAD:    enable the ability to receive characters
   */
  newtio.c_cflag = baud_rate | CRTSCTS | CS8 | CLOCAL | CREAD;

  /*
    IGNPAR:  Ignore bytes with parity errors
    ICRNL:   map CR to NL (so that other devices
    will terminate input)
   */
  newtio.c_iflag = IGNPAR | ICRNL;

  /*
    ICANON:  enable canonical input
   */
  newtio.c_lflag = ICANON;

  // Initialize all control character (we disable them)
  newtio.c_cc[VINTR]    = 0;     /* Ctrl-c */ 
  newtio.c_cc[VQUIT]    = 0;     /* Ctrl-\ */
  newtio.c_cc[VERASE]   = 0;     /* del */
  newtio.c_cc[VKILL]    = 0;     /* @ */
  newtio.c_cc[VEOF]     = 4;     /* Ctrl-d */
  newtio.c_cc[VTIME]    = 0;     /* inter-character timer unused */
  newtio.c_cc[VMIN]     = 1;     /* blocking read until 1 character arrives */
  newtio.c_cc[VSWTC]    = 0;     /* '\0' */
  newtio.c_cc[VSTART]   = 0;     /* Ctrl-q */ 
  newtio.c_cc[VSTOP]    = 0;     /* Ctrl-s */
  newtio.c_cc[VSUSP]    = 0;     /* Ctrl-z */
  newtio.c_cc[VEOL]     = 0;     /* '\0' */
  newtio.c_cc[VREPRINT] = 0;     /* Ctrl-r */
  newtio.c_cc[VDISCARD] = 0;     /* Ctrl-u */
  newtio.c_cc[VWERASE]  = 0;     /* Ctrl-w */
  newtio.c_cc[VLNEXT]   = 0;     /* Ctrl-v */
  newtio.c_cc[VEOL2]    = 0;     /* '\0' */
  
  // clean the line of the device
  tcflush(fd, TCIFLUSH);

  // activate the new settings
  tcsetattr(fd, TCSANOW, &newtio);

  /* the actual program */
  
  while(GO){
    // Read a query
    ssize_t query_size = read(fd, query_buf, 2);
    if(query_size == -1) {
      perror("[ERROR] Impossible to read from device ");
      exit(EXIT_FAILURE);
    }

    // Select the service (the first byte)
    switch(query_buf[0]) {
    case 1:
      // Create the response
      service1[query_buf[1]]();
      // Write the response
      ssize_t bytes_written = write(fd, response_buf, 8);
      if(bytes_written == -1){
	perror("[ERROR] Impossible to write to device ");
	exit(EXIT_FAILURE);
      }
      break;
    case 10:
      GO = false;
    default:
      fprintf(stderr, "Service not recognized\n");
    }
  }
  tcflush(fd, TCIFLUSH);
  tcsetattr(fd, TCSANOW, &oldtio);
  close(fd);
  return 0;
}
