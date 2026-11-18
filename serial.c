#include <stdio.h>   
#include <unistd.h>  
#include <fcntl.h>   //til at åbne speciale filer
#include <termios.h> // terminal bibliotek, bruges til serial port. 
#include <errno.h>
#include <string.h>

//kilder for denne fil:
// https://man7.org/linux/man-pages/man3/termios.3.html


#define MSG_SIZE 1024 // 1 kb
#define TEST_MAX_MSG 100 // 100 beskeder i alt

const char * enhed_stil = "/dev/ttyACM1";

// vores enhed hedder TTYACM* på Linux, men kan også hedde andre navner.

int main(void)    {

  int fd; // int værdi som giver et tal for hvilket "fil" det drejer sig om



  /* på linux og andre UNIX systemer findes speciale filer som kan åbnes næsten som filer. open() og close() er skabt udelukkende for disse speciale filer, samt read() og write() */
  /* man kan tænke på det som enheder der repræsenteres af speciale filer, således er enhederne tilgålige fra stil som /dev/, som står for devices, derfor er fleste device drivers her. */


  
  // ORDWR giver tilladelse til at skrive og aflæse
  fd = open("/dev/ttyACM1", O_RDWR );

  if (fd == -1)
   {
	perror("opent: fejl på /dev/ttyACM1 - ");
   } else
	fcntl(fd, F_SETFL, 0);


    struct termios tty;
      

    //baut rate som i arduino IDE
 cfsetispeed(&tty, B9600);
 cfsetospeed(&tty, B9600);


 // falske bits, betyder ingenting for os, men for forståelsensskyld:
 // cstopb fortæller skal være to stop bits i serial forbindelsen
 //csize er det samme 
   

    //en byte er 8 bits flag
    tty.c_cflag |= CS8;
    // aflæs, og ignorer signalet for at vente på data, i tilfældet bærbaren ikke kan fange det.

    tty.c_cflag |= CREAD | CLOCAL;



    //gem alt og bind til vores serial port FD TCSANOW gør at man ændrer dataen øjeblikkeligt.
 if (tcsetattr(fd, TCSANOW, &tty) != 0) {
    printf("fejl %i fra tcsetattr: %s\n", errno, strerror(errno));
 }



 // 1024 1 kb per besked, gange 100 antal beskeder.
 

      char fstr[1024 * 100];
      char c;
      int i = 0;

      //vent for at samle data
      delay(100);
      read(fd, &fstr, sizeof(fstr));


      //gem logs i en fil
      FILE * logs_file = fopen("logs_file.txt", "a+");
      fprintf(logs_file, "%s", fstr);



      // free() alt

      fclose(logs_file);
      close(fd);

      return (fd);
}
