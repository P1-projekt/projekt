
#include <Arduino.h>          // Grundlæggende Arduino-funktioner
#include <Wire.h>             // I2C-kommunikation med sensoren
#include <Adafruit_Sensor.h>  // Adafruit's fælles sensorbibliotek
#include <Adafruit_MPU6050.h> // Bibliotek til MPU-6050


// ====================================================
// INDSTILLINGER
// ====================================================

// Hvor lang tid forsøget skal vare.
// 10.000.000 mikrosekunder svarer til 10 sekunder.
#define MAX_ELAPSED_TIME 10000000UL

// Baud rate bestemmer hastigheden på kommunikationen
// mellem Arduino og computeren.
#define BAUD_RATE 230400


// ====================================================
// GLOBALE VARIABLER
// ====================================================

// Tidspunktet hvor målingen starter.
unsigned long StartTime;

// Tiden siden målingens start.
unsigned long elapsed;

// Variabel til at registrere, om en ny måling er klar.
// Ændres af interrupt-funktionen.
volatile bool dataReady = false;

// Angiver om målingen stadig er aktiv.
bool measurementRunning = true;

// Opretter et objekt til MPU-6050-sensoren.
Adafruit_MPU6050 mpu;


// ====================================================
// INTERRUPT-FUNKTION
// ====================================================

// Denne funktion kaldes automatisk, når MPU-6050
// giver besked om, at en ny måling er klar.
//
// Sensorens INT-pin forbindes til Arduinoens D2.
void sensorInterrupt() {

    // Fortæller hovedprogrammet, at nye data er klar.
    dataReady = true;

}


// ====================================================
// SETUP
// ====================================================

// setup() køres én gang, når Arduinoen starter.
void setup() {

    // Starter Serial-kommunikationen.
    Serial.begin(BAUD_RATE);

    // Starter I2C-kommunikationen.
    Wire.begin();


    // ------------------------------------------------
    // START MPU-6050
    // ------------------------------------------------

    // Forsøger at starte MPU-6050.
    // Standard I2C-adressen er 0x68.
    if (!mpu.begin(0x68)) {

        Serial.println("ERROR: MPU6050 not found!");

        // Stopper programmet, hvis sensoren ikke findes.
        while (1);

    }


    // Indstiller accelerometerets måleområde til +/- 2 G.
    mpu.setAccelerometerRange(MPU6050_RANGE_2_G);

    // Indstiller gyroskopets måleområde.
    // Vi bruger ikke gyroskopdata i denne måling,
    // men vælger alligevel et måleområde.
    mpu.setGyroRange(MPU6050_RANGE_250_DEG);

    // Indstiller sensorens digitale lavpasfilter.
    // 94 Hz er filterets omtrentlige båndbredde.
    mpu.setFilterBandwidth(MPU6050_BAND_94_HZ);

    // Indstiller sensorens sample rate.
    //
    // Med DLPF aktiveret er grundfrekvensen 1000 Hz.
    // Divider 1 giver:
    // 1000 / (1 + 1) = 500 Hz.
    mpu.setSampleRateDivisor(1);


    // ------------------------------------------------
    // AKTIVER DATA READY INTERRUPT
    // ------------------------------------------------

    // MPU-6050 har interne registre til interrupt-indstillinger.
    //
    // Register 0x38 = INT_ENABLE.
    // Bit 0 = DATA_RDY_EN.
    //
    // Værdien 0x01 aktiverer DATA READY-interruptet.

    Wire.beginTransmission(0x68);
    Wire.write(0x38);
    Wire.write(0x01);
    Wire.endTransmission();


    // Konfigurerer Arduinoens D2 som interrupt-input.
    //
    // RISING betyder, at interruptet aktiveres,
    // når signalet går fra LOW til HIGH.
    attachInterrupt(
        digitalPinToInterrupt(2),
        sensorInterrupt,
        RISING
    );


    // ------------------------------------------------
    // START MÅLING
    // ------------------------------------------------

// Sender besked om, at målingen starter.
Serial.println("START");

// Starter tidtagningen efter START er sendt.
StartTime = micros();

}


// ====================================================
// LOOP
// ====================================================

// loop() gentages konstant, mens Arduinoen kører.
void loop() {

    // Hvis målingen er afsluttet, foretages der ikke flere målinger.
    if (!measurementRunning) {
        return;
    }


    // Henter det aktuelle tidspunkt.
    unsigned long currentTime = micros();

    // Beregner tiden siden målingens start.
    // Resultatet er i mikrosekunder.
    elapsed = currentTime - StartTime;


    // ------------------------------------------------
    // KONTROL AF MÅLETID
    // ------------------------------------------------

    // Beregner tiden siden målingens start.
    elapsed = micros() - StartTime;

    // Kontrollerer om der er gået 10 sekunder.
    if (elapsed >= MAX_ELAPSED_TIME) {

        // Stopper målingen.
        measurementRunning = false;

        // Sender afslutningsbesked til computeren.
        Serial.println("END");
        
        return;
    }


    // ------------------------------------------------
    // KONTROL AF SENSOR DATA READY
    // ------------------------------------------------

    // Kontrollerer om sensoren har meldt,
    // at en ny måling er klar.
    if (dataReady) {

        // Slår interrupts midlertidigt fra,
        // mens vi nulstiller flaget.
        noInterrupts();

        dataReady = false;

        interrupts();


        // Opretter variabler til sensorens målinger.
        sensors_event_t acceleration;
        sensors_event_t gyro;
        sensors_event_t temperature;


        // Henter accelerationsdata, gyroskopdata
        // og temperatur fra MPU-6050.
        mpu.getEvent(&acceleration, &gyro, &temperature);


        // Henter tidspunktet for behandlingen af målingen.
        // Tiden angives i mikrosekunder.
        unsigned long sampleTime = micros() - StartTime;


        // ------------------------------------------------
        // GEM ACCELERATIONSVÆRDIER
        // ------------------------------------------------

        // Acceleration i X-retningen (m/s^2).
        float x = acceleration.acceleration.x;

        // Acceleration i Y-retningen (m/s^2).
        float y = acceleration.acceleration.y;

        // Acceleration i Z-retningen (m/s^2).
        float z = acceleration.acceleration.z;


        // ------------------------------------------------
        // SEND DATA TIL COMPUTEREN
        // ------------------------------------------------

        // Sender X-accelerationen med 3 decimaler.
        Serial.print(x, 3);

        Serial.print(",");

        // Sender Y-accelerationen med 3 decimaler.
        Serial.print(y, 3);

        Serial.print(",");

        // Sender Z-accelerationen med 3 decimaler.
        // println afslutter linjen med et linjeskift.
        Serial.println(z, 3);

    }
}
