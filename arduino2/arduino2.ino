#include <Arduino.h>
#include <time.h>



#define MAX_ELAPSED_TIME (1000) // hvor længe skal jeg vente indtil optage data?
unsigned long last_check;
unsigned long StartTime;



void setup() {


Serial.begin(9600);
unsigned long StartTime = millis(); //optag tid siden program opstart
Serial.println("Starttime: %ul\nprogram has format: <data>: at <elapsed time>");
Serial.println(StartTime);
}


void loop() {

unsigned long elapsed = millis() - StartTime; // hvor længe er gået siden vi startede?

signed long vibration_sensor_data = 0; //vores data skal indskrives her

signed long Delta_time = millis() - last_check; //forskel i tid

if (Delta_time >= MAX_ELAPSED_TIME) { // hvis det er gået et sekund, gør dette...

Serial.print(vibration_sensor_data);
Serial.println(": at");
Serial.print(elapsed);

Serial.print(" DT:");
Serial.println(Delta_time);


//optag sidste tjek's tidspunkt
last_check = millis();

} 


}
