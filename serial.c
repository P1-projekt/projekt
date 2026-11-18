#include <stdio.h>   
#include <unistd.h>  
#include <fcntl.h>   // File control definitions 
#include <termios.h> // POSIX terminal control definitions 
#include <errno.h>
#include <string.h>
    /*
     * 'open_port()' - Open serial port 1.
     *
     * Returns the file descriptor on success or -1 on error.
     */

int main(void)    {

  int fd; /* File descriptor for the port */


      fd = open("/dev/ttyACM1", O_RDWR | O_NOCTTY | O_NDELAY);
      if (fd == -1)
      {
       /*
	* Could not open the port.
	*/

	perror("open_port: Unable to open /dev/ttyACM1 - ");
      }
      else
	fcntl(fd, F_SETFL, 0);


      struct termios tty;
      


 cfsetispeed(&tty, B9600);
 cfsetospeed(&tty, B9600);
 
   tty.c_cflag &= ~PARENB;
    tty.c_cflag &= ~CSTOPB;
    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8;
    tty.c_cflag |= CREAD | CLOCAL;

 if (tcsetattr(fd, TCSANOW, &tty) != 0) {
    printf("Error %i from tcsetattr: %s\n", errno, strerror(errno));
 }
 

      char fstr[1024 * 100];
      char c;
      int i = 0;


      delay(100);
      
      read(fd, &fstr, sizeof(fstr));
      


      FILE * logs_file = fopen("logs_file.txt", "a+");
      fprintf(logs_file, "%s", fstr);


      fclose(logs_file);
      close(fd);

      return (fd);
}
