
#include <Arduino.h>          // Grundlæggende Arduino-funktioner
#include <Wire.h>             // I2C-kommunikation med sensoren
#include <Adafruit_Sensor.h>  // Adafruits fælles sensorbibliotek
#include <Adafruit_MPU6050.h> // Bibliotek til MPU-6050


// ====================================================
// INDSTILLINGER
// ====================================================

// Måletiden er 10 sekunder.
#define MAX_ELAPSED_TIME 10000000UL

// Baud rate for Serial-kommunikation.
#define BAUD_RATE 230400


// ====================================================
// GLOBALE VARIABLER
// ====================================================

// Tidspunktet hvor målingen starter.
unsigned long StartTime;

// Tiden siden målingens start.
unsigned long elapsed;

// Flag der fortæller, om nye sensordata er klar.
volatile bool dataReady = false;

// Tæller alle interrupts fra MPU-6050.
volatile uint32_t interruptCount = 0;

// Tæller antallet af målinger sendt via Serial.
uint32_t sampleCount = 0;

// Angiver om målingen stadig er aktiv.
bool measurementRunning = true;

// Opretter sensorobjektet.
Adafruit_MPU6050 mpu;


// ====================================================
// INTERRUPT-FUNKTION
// ====================================================

// Funktionen kaldes, hver gang MPU-6050 melder,
// at en ny måling er klar.
void sensorInterrupt() {

    // Registrerer et nyt interrupt.
    interruptCount++;

    // Fortæller hovedprogrammet, at data er klar.
    dataReady = true;
}


// ====================================================
// SETUP
// ====================================================

void setup() {

    // Starter Serial-kommunikationen.
    Serial.begin(BAUD_RATE);

    // Starter I2C-kommunikationen.
    Wire.begin();


    // ------------------------------------------------
    // START MPU-6050
    // ------------------------------------------------

    if (!mpu.begin(0x68)) {

        Serial.println("ERROR: MPU6050 not found!");

        while (1);
    }

    // Accelerometerets måleområde: +/- 2 G.
    mpu.setAccelerometerRange(MPU6050_RANGE_2_G);

    // Gyroskopets måleområde.
    mpu.setGyroRange(MPU6050_RANGE_250_DEG);

    // Aktiverer sensorens digitale lavpasfilter.
    mpu.setFilterBandwidth(MPU6050_BAND_94_HZ);

    // Indstiller sample rate til 500 Hz.
    mpu.setSampleRateDivisor(1);


    // ------------------------------------------------
    // AKTIVER DATA READY INTERRUPT
    // ------------------------------------------------

    // Register 0x38 er INT_ENABLE.
    // Bit 0 aktiverer DATA_READY-interruptet.

    Wire.beginTransmission(0x68);
    Wire.write(0x38);
    Wire.write(0x01);
    Wire.endTransmission();

    // Forbinder sensorens INT-pin til Arduino D2.
    attachInterrupt(
        digitalPinToInterrupt(2),
        sensorInterrupt,
        RISING
    );


    // ------------------------------------------------
    // START MÅLING
    // ------------------------------------------------

    // Venter på at Serial er klar.
    //while (!Serial) {
    //}

    // Giver computeren tid til at starte modtagelsen.
    delay(2000);

    // Fortæller C-programmet, at data begynder.
    Serial.println("START");

    // Starter tidtagningen.
    StartTime = micros();
}


// ====================================================
// LOOP
// ====================================================

void loop() {

    // Afslutter loopet, hvis målingen er stoppet.
    if (!measurementRunning) {
        return;
    }


    // ------------------------------------------------
    // KONTROL AF MÅLETID
    // ------------------------------------------------

    // Beregner tiden siden målingens start.
    elapsed = micros() - StartTime;

    // Kontrollerer om der er gået 10 sekunder.
    if (elapsed >= MAX_ELAPSED_TIME) {

        measurementRunning = false;

        // Kopierer interrupt-tælleren sikkert.
        // Interrupts deaktiveres kortvarigt, fordi
        // Arduino Uno er en 8-bit mikrocontroller.
        noInterrupts();
        uint32_t totalInterrupts = interruptCount;
        interrupts();

        // Udskriver målingens faktiske varighed.
        Serial.print("ELAPSED_US: ");
        Serial.println(elapsed);

        // Udskriver antallet af interrupts.
        Serial.print("INTERRUPTS: ");
        Serial.println(totalInterrupts);

        // Udskriver antallet af sendte målinger.
        Serial.print("SAMPLES_SENT: ");
        Serial.println(sampleCount);

        // Fortæller C-programmet, at data er afsluttet.
        Serial.println("END");

        // Sikrer at alle data er sendt.
        Serial.flush();

        return;
    }


    // ------------------------------------------------
    // KONTROL AF SENSOR DATA READY
    // ------------------------------------------------

    if (dataReady) {

        // Nulstiller flaget sikkert.
        noInterrupts();
        dataReady = false;
        interrupts();


        // Opretter variabler til sensordata.
        sensors_event_t acceleration;
        sensors_event_t gyro;
        sensors_event_t temperature;

        // Henter de nyeste data fra MPU-6050.
        mpu.getEvent(
            &acceleration,
            &gyro,
            &temperature
        );


        // ------------------------------------------------
        // HENT ACCELERATION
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

        Serial.print(x, 3);
        Serial.print(",");

        Serial.print(y, 3);
        Serial.print(",");

        Serial.println(z, 3);

        // Registrerer at en måling er sendt.
        sampleCount++;
    }
}
