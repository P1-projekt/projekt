#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>

#define max_inputs 5000

double x[max_inputs];
double y[max_inputs];
double z[max_inputs];

// --------------------------------------------------
// DATA INPUT
// Modtager data fra Arduino via COM-porten
// Gemmer X-, Y- og Z-værdier i separate arrays
// --------------------------------------------------

int data_input(double x[], double y[], double z[]) {
    // Opretter forbindelse til Arduinoens COM-port
    HANDLE serial = CreateFileA(
        "\\\\.\\COM4",       // Arduinoens COM-port
        GENERIC_READ,        // Vi skal kun modtage data
        0,                   // COM-porten må ikke deles
        NULL,                // Standard sikkerhedsindstillinger
        OPEN_EXISTING,       // Åbner en eksisterende COM-port
        0,                   // Standardindstillinger
        NULL                 // Ingen alternativ filhåndtering
    );

    // Kontrollerer, om COM-porten blev åbnet korrekt
    if (serial == INVALID_HANDLE_VALUE)
    {
        printf("Porten kunne ikke aabnes!\n");
        return -1;
    }

    DCB settings = {0};
    settings.DCBlength = sizeof(settings);

    GetCommState(serial, &settings);

    settings.BaudRate = 230400;
    settings.ByteSize = 8;
    settings.StopBits = ONESTOPBIT;
    settings.Parity = NOPARITY;

    if (!SetCommState(serial, &settings)) {
        printf("Kunne ikke konfiguere COM-porten \n");
        CloseHandle(serial);
        return -1;
    }

    COMMTIMEOUTS  timeout = {0};

    timeout.ReadIntervalTimeout = 50;
    timeout.ReadTotalTimeoutConstant = 50;

    // Anvender timeout-indstillingerne
    if (!SetCommTimeouts(serial, &timeout))
    {
        printf("Kunne ikke indstille timeout\n");
        CloseHandle(serial);
        return -1;
    }

    //PurgeComm(serial, PURGE_RXCLEAR);

    char buffer[128];

    char line[128];

    DWORD BytesRead;

    int sample_count = 0;

    int line_length = 0;

    int discard_line = 0;

    printf("Venter paa data \n");

    while (sample_count < max_inputs) {
        if (!ReadFile(serial, buffer, sizeof(buffer), &BytesRead, NULL)) {
            printf("Fejl ved modtagelse af data \n");
            CloseHandle(serial);
            return -1;
        }

        if (BytesRead > 0) {
            printf("Modtog %lu bytes fra Arduino\n",
                   (unsigned long)BytesRead);
            fflush(stdout);
        }

        for (DWORD i = 0; i < BytesRead; i++) {
            if (buffer[i] == '\n') {
                if (!discard_line) {
                    line[line_length] = '\0';
                    line[strcspn(line, "\r")] = '\0';

                    if (strcmp(line, "END") == 0) {
                        goto finished;
                    }

                    // Udskriver diagnostiske oplysninger fra Arduinoen.
                    if (strncmp(line, "ELAPSED_US:", 11) == 0 ||
                        strncmp(line, "INTERRUPTS:", 11) == 0 ||
                        strncmp(line, "SAMPLES_SENT:", 13) == 0) {

                        printf("%s\n", line);
                        fflush(stdout);
                        }

                    if (strcmp(line, "START") != 0 &&
                        strcmp(line, "X,Y,Z") != 0 &&
                        line_length > 0) {

                        double tempx, tempy, tempz;

                        if (sscanf(line, "%lf,%lf,%lf",
                            &tempx, &tempy, &tempz) == 3) {
                            x[sample_count] = tempx;
                            y[sample_count] = tempy;
                            z[sample_count] = tempz;
                            sample_count++;
                            if (sample_count % 100 == 0) {
                                printf("Gyldige maalinger: %d\n", sample_count);
                                fflush(stdout);
                            }
                        }
                    }
                }
                line_length = 0;
                discard_line = 0;
            }
            else {
                if (!discard_line) {
                    if (line_length < (int)sizeof(line) - 1) {
                        line[line_length] = buffer[i];
                        line_length++;
                    }
                    else {
                        discard_line = 1;
                    }
                }
            }
        }
    }
    finished:

    CloseHandle(serial);

    return sample_count;
}

int main(void) {
    // Starter modtagelsen af data fra Arduinoen
    int sample_count = data_input(x, y, z);

    // Kontrollerer, om der opstod en fejl under modtagelsen
    if (sample_count < 0)
    {
        printf("Fejl: Data kunne ikke modtages!\n");
        return 1;
    }

    // Udskriver antallet af modtagne målinger
    printf("Modtagne maalinger: %d\n", sample_count);

    // Viser de første fem målinger som kontrol
    printf("\nDe foerste maalinger:\n");

    for (int i = 0; i < sample_count && i < 5; i++)
    {
        printf("X: %.3f  Y: %.3f  Z: %.3f\n",
               x[i], y[i], z[i]);
    }

    // Afslutter programmet
    return 0;
}