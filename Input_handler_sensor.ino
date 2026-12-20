#include <Arduino.h>     // Grundlæggende Arduino-funktioner
#include <Wire.h>        // I2C-kommunikation med sensoren
#include <MPU6500_WE.h>  // Bibliotek til MPU-6500


// ====================================================
// INDSTILLINGER
// ====================================================

// Måletiden er 10 sekunder.
#define MAX_ELAPSED_TIME 10000000UL

// Baud rate for Serial-kommunikation.
#define BAUD_RATE 230400

// Sensorens I2C-adresse.
#define MPU6500_ADDRESS 0x68

// Arduinoens interrupt-pin.
#define INTERRUPT_PIN 2

// Omregningsfaktor fra g til m/s^2.
#define GRAVITY 9.80665f


// ====================================================
// GLOBALE VARIABLER
// ====================================================

// Tidspunktet hvor målingen starter.
unsigned long StartTime;

// Tiden siden målingens start.
unsigned long elapsed;

// Flag der fortæller, om nye sensordata er klar.
volatile bool dataReady = false;

// Tæller alle interrupts fra MPU-6500.
volatile uint32_t interruptCount = 0;

// Tæller antallet af målinger sendt via Serial.
uint32_t sampleCount = 0;

// Angiver om målingen stadig er aktiv.
bool measurementRunning = true;

// Opretter sensorobjektet.
MPU6500_WE mpu = MPU6500_WE(MPU6500_ADDRESS);


// ====================================================
// INTERRUPT-FUNKTION
// ====================================================

// Funktionen kaldes, hver gang MPU-6500 melder,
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

    // Forhindrer Arduinoen i at hænge ved I2C-fejl.
    Wire.setWireTimeout(25000, true);


    // ------------------------------------------------
    // START MPU-6500
    // ------------------------------------------------

    if (!mpu.init()) {

        Serial.println("ERROR: MPU6500 not found!");

        while (1);
    }

    // Øger I2C-hastigheden til 400 kHz.
    Wire.setClock(400000);

    // Accelerometerets måleområde: +/- 2 G.
    mpu.setAccRange(MPU6500_ACC_RANGE_2G);

    // Gyroskopets måleområde: +/- 250 grader/sekund.
    mpu.setGyrRange(MPU6500_GYRO_RANGE_250);

    // Aktiverer gyroskopets digitale lavpasfilter.
    mpu.enableGyrDLPF();

    // Indstiller gyroskopets lavpasfilter til 92 Hz.
    mpu.setGyrDLPF(MPU6500_DLPF_2);

    // Aktiverer accelerometerets digitale lavpasfilter.
    mpu.enableAccDLPF(true);

    // Indstiller accelerometerets lavpasfilter til 92 Hz.
    mpu.setAccDLPF(MPU6500_DLPF_2);

    // Indstiller sample rate til 500 Hz.
    // 1000 Hz / (1 + 1) = 500 Hz.
    mpu.setSampleRateDivider(1);


    // ------------------------------------------------
    // KONFIGURER DATA READY INTERRUPT
    // ------------------------------------------------

    // Konfigurerer Arduinoens interrupt-pin som input.
    pinMode(INTERRUPT_PIN, INPUT);

    // Interrupt-signalet bliver HIGH ved nye data.
    mpu.setIntPinPolarity(MPU6500_ACT_HIGH);

    // Interrupt-signalet udsendes som en kort puls.
    mpu.enableIntLatch(false);

    // Interrupt-status kan nulstilles ved læsning.
    mpu.enableClearIntByAnyRead(true);

    // Deaktiverer interrupt indtil målingen starter.
    mpu.disableInterrupt(MPU6500_DATA_READY);


    // ------------------------------------------------
    // START MÅLING
    // ------------------------------------------------

    // Giver computeren tid til at starte modtagelsen.
    delay(2000);

    // Nulstiller tidligere interrupt-status.
    mpu.readAndClearInterrupts();

    // Fortæller C-programmet, at data begynder.
    Serial.println("START");
    Serial.flush();

    // Forbinder sensorens INT-pin til Arduino D2.
    attachInterrupt(
        digitalPinToInterrupt(INTERRUPT_PIN),
        sensorInterrupt,
        RISING
    );

    // Starter tidtagningen.
    StartTime = micros();

    // Aktiverer sensorens DATA READY interrupt.
    mpu.enableInterrupt(MPU6500_DATA_READY);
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

        // Stopper modtagelsen af interrupts.
        detachInterrupt(
            digitalPinToInterrupt(INTERRUPT_PIN)
        );

        // Deaktiverer sensorens DATA READY interrupt.
        mpu.disableInterrupt(MPU6500_DATA_READY);

        // Kopierer interrupt-tælleren sikkert.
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

    // Kopierer og nulstiller flaget sikkert.
    noInterrupts();

    bool newData = dataReady;
    dataReady = false;

    interrupts();

    if (newData) {

        // Henter accelerationsdata fra MPU-6500.
        // Biblioteket returnerer værdier i g.
        xyzFloat acceleration = mpu.getGValues();


        // ------------------------------------------------
        // HENT ACCELERATION
        // ------------------------------------------------

        // Omregner acceleration fra g til m/s^2.
        float x = acceleration.x * GRAVITY;
        float y = acceleration.y * GRAVITY;
        float z = acceleration.z * GRAVITY;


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