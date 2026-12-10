#include <stdio.h>   // Giver adgang til printf() og andre input/output-funktioner.
#include <windows.h> // Giver adgang til Windows-funktioner som COM-port og ReadFile().
#include <string.h>  // Giver adgang til tekstfunktioner som strcmp(), strncmp() og strcspn().
#include <stdlib.h>  // Giver adgang til generelle standardfunktioner.

// Antallet af målinger, som vi maksimalt kan gemme.
// Der er plads til 5000 målinger for hver akse.
#define MAX_INPUTS 5000

// Tre arrays, der gemmer accelerationsmålingerne fra MPU-6050.
double x[MAX_INPUTS];
double y[MAX_INPUTS];
double z[MAX_INPUTS];

// --------------------------------------------------
// DATA INPUT
// Modtager data fra Arduino via COM-porten.
// Gemmer X-, Y- og Z-værdier i separate arrays.
// --------------------------------------------------

int data_input(double x[], double y[], double z[])
{

    // Opretter forbindelse til Arduinoens COM-port.
    // COM4 er den port, som Arduinoen er tilsluttet.
    HANDLE serial = CreateFileA(
        "\\\\.\\COM4", // Arduinoens COM-port.
        GENERIC_READ,  // Vi skal kun modtage data.
        0,             // COM-porten må ikke deles med andre programmer.
        NULL,          // Standard sikkerhedsindstillinger.
        OPEN_EXISTING, // Åbner en eksisterende COM-port.
        0,             // Standardindstillinger.
        NULL           // Ingen alternativ filhåndtering.
    );

    // Kontrollerer, om COM-porten blev åbnet korrekt.
    // INVALID_HANDLE_VALUE betyder, at åbningen mislykkedes.
    if (serial == INVALID_HANDLE_VALUE)
    {
        printf("Porten kunne ikke aabnes!\n");
        return -1; // Returnerer -1 for at angive en fejl.
    }

    // DCB indeholder indstillingerne for den serielle forbindelse.
    // {0} sørger for, at alle felter starter med værdien 0.
    DCB settings = {0};

    // Angiver størrelsen på DCB-strukturen.
    // Windows bruger denne oplysning, når indstillingerne læses og ændres.
    settings.DCBlength = sizeof(settings);

    // Henter de nuværende indstillinger for COM-porten.
    GetCommState(serial, &settings);

    // Indstiller baud rate til 230400 bit pr. sekund.
    // Skal være den samme hastighed som i Arduino-koden.
    settings.BaudRate = 230400;

    // Hver datapakke består af 8 databits.
    settings.ByteSize = 8;

    // Der bruges 1 stopbit til at afslutte hvert tegn.
    settings.StopBits = ONESTOPBIT;

    // Der bruges ingen paritetsbit til fejlkontrol.
    settings.Parity = NOPARITY;

    // Forsøger at anvende de nye indstillinger på COM-porten.
    if (!SetCommState(serial, &settings))
    {
        printf("Kunne ikke konfigurere COM-porten\n");
        CloseHandle(serial); // Lukker COM-porten, inden funktionen afsluttes.
        return -1;
    }

    // COMMTIMEOUTS bestemmer, hvor længe programmet venter på data.
    COMMTIMEOUTS timeout = {0};

    // Maksimal ventetid mellem modtagne tegn i millisekunder.
    timeout.ReadIntervalTimeout = 50;

    // Maksimal ekstra ventetid ved læsning i millisekunder.
    timeout.ReadTotalTimeoutConstant = 50;

    // Anvender timeout-indstillingerne på COM-porten.
    if (!SetCommTimeouts(serial, &timeout))
    {
        printf("Kunne ikke indstille timeout\n");
        CloseHandle(serial);
        return -1;
    }

    // Buffer til midlertidigt at modtage bytes fra Arduinoen.
    // ReadFile() læser data ind i denne buffer.
    char buffer[128];

    // Buffer til at samle en hel tekstlinje fra Arduinoen.
    // Arduinoen sender én linje ad gangen, afsluttet med newline.
    char line[128];

    // BytesRead fortæller, hvor mange bytes ReadFile() modtog.
    DWORD BytesRead;

    // Tæller antallet af gyldige målinger, der er gemt i arrays.
    int sample_count = 0;

    // Holder styr på, hvor mange tegn der aktuelt er i line-bufferen.
    int line_length = 0;

    // Bruges, hvis en modtaget linje bliver for lang til line-bufferen.
    // I så fald ignoreres resten af linjen.
    int discard_line = 0;

    // Informerer brugeren om, at programmet venter på data fra Arduinoen.
    printf("Venter paa data\n");

    // Fortsætter med at modtage data, indtil vi har nået den maksimale
    // kapacitet i arrays eller modtaget afslutningssignalet END.
    while (sample_count < MAX_INPUTS)
    {

        // Forsøger at læse op til 128 bytes fra Arduinoens COM-port.
        // BytesRead fortæller, hvor mange bytes der faktisk blev modtaget.
        if (!ReadFile(serial, buffer, sizeof(buffer), &BytesRead, NULL))
        {
            printf("Fejl ved modtagelse af data\n");
            CloseHandle(serial);
            return -1;
        }

        // Udskriver antallet af modtagne bytes.
        if (BytesRead > 0)
        {
            printf("Modtog %lu bytes fra Arduino\n",
                   (unsigned long)BytesRead);

            // Sørger for, at udskriften vises med det samme i konsollen.
            fflush(stdout);
        }

        // Gennemgår alle de bytes, som netop er modtaget.
        // En ReadFile()-læsning indeholder ikke nødvendigvis hele linjer.
        for (DWORD i = 0; i < BytesRead; i++)
        {

            // Kontrollerer, om den aktuelle byte er newline ('\n').
            // Det betyder, at en hel linje er modtaget.
            if (buffer[i] == '\n')
            {

                // Behandler kun linjen, hvis den ikke allerede er blevet
                // markeret til at blive ignoreret.
                if (!discard_line)
                {

                    // Tilføjer '\0' for at gøre tegnene til en C-tekststreng.
                    line[line_length] = '\0';

                    // Fjerner eventuelt carriage return ('\r') fra linjen.
                    // Arduinoens linjeskift kan bestå af både \r og \n.
                    line[strcspn(line, "\r")] = '\0';

                    // Kontrollerer, om Arduinoen har sendt afslutningssignalet.
                    // END betyder, at målingen er færdig.
                    if (strcmp(line, "END") == 0)
                    {
                        goto finished;
                    }

                    // Kontrollerer, om linjen indeholder diagnostiske
                    // oplysninger fra Arduinoen.
                    // Disse oplysninger er ikke accelerationsmålinger.
                    if (strncmp(line, "ELAPSED_US:", 11) == 0 ||
                        strncmp(line, "INTERRUPTS:", 11) == 0 ||
                        strncmp(line, "SAMPLES_SENT:", 13) == 0)
                    {

                        // Udskriver den diagnostiske linje.
                        printf("%s\n", line);
                        fflush(stdout);
                    }

                    // Ignorerer START og en eventuel CSV-overskrift.
                    // Tomme linjer ignoreres også.
                    // Kun andre linjer undersøges som mulige målinger.
                    if (strcmp(line, "START") != 0 &&
                        strcmp(line, "X,Y,Z") != 0 &&
                        line_length > 0)
                    {

                        // Midlertidige variabler til de tre accelerationsværdier.
                        double tempx, tempy, tempz;

                        // Forsøger at læse tre kommaseparerede tal fra linjen.
                        // %lf bruges til at læse double-værdier.
                        // sscanf() returnerer antallet af værdier, der blev læst.
                        if (sscanf(line, "%lf,%lf,%lf",
                                   &tempx, &tempy, &tempz) == 3)
                        {

                            // Gemmer X-, Y- og Z-værdierne i deres respektive arrays.
                            x[sample_count] = tempx;
                            y[sample_count] = tempy;
                            z[sample_count] = tempz;

                            // Øger antallet af gemte målinger med én.
                            sample_count++;

                            // Udskriver status for hver 100. gyldige måling.
                            if (sample_count % 100 == 0)
                            {
                                printf("Gyldige maalinger: %d\n", sample_count);
                                fflush(stdout);
                            }
                        }
                    }
                }

                // Nulstiller linjens længde, så næste linje kan begynde.
                line_length = 0;

                // Nulstiller flaget, så næste linje kan behandles.
                discard_line = 0;
            }

            // Hvis den aktuelle byte ikke er newline, tilføjes den til linjen.
            else
            {

                // Tilføjer kun tegn, hvis linjen ikke allerede er for lang.
                if (!discard_line)
                {

                    // Kontrollerer, at der stadig er plads i line-bufferen.
                    // Der reserveres én plads til afsluttende '\0'.
                    if (line_length < (int)sizeof(line) - 1)
                    {

                        // Tilføjer den modtagne byte til den aktuelle linje.
                        line[line_length] = buffer[i];

                        // Øger linjens længde med én.
                        line_length++;
                    }

                    // Hvis linjen er for lang, ignoreres resten af den.
                    else
                    {
                        discard_line = 1;
                    }
                }
            }
        }
    }

    for (int i = 0; i < sample_count && i < 5; i++)
    {

        // Udskriver X-, Y- og Z-værdierne med tre decimaler.
        printf("X: %.3f  Y: %.3f  Z: %.3f\n",
               x[i], y[i], z[i]);
    }

// Programmet fortsætter hertil, når Arduinoen har sendt END,
// eller når det maksimale antal målinger er nået.
finished:

    // Lukker COM-porten og frigiver Windows' ressourcer.
    CloseHandle(serial);

    // Returnerer antallet af gyldige målinger til main().
    return sample_count;
}

// --------------------------------------------------
// MAIN
// Programmets hovedfunktion.
// Starter dataindsamlingen og viser resultaterne.
// --------------------------------------------------
/*
int main(void) {

    // Starter modtagelsen af data fra Arduinoen.
    // Funktionen returnerer antallet af målinger eller -1 ved fejl.
    int sample_count = data_input(x, y, z);

    // Kontrollerer, om der opstod en fejl under modtagelsen.
    if (sample_count < 0) {
        printf("Fejl: Data kunne ikke modtages!\n");
        return 1; // Afslutter programmet med en fejlkode.
    }

    // Udskriver det samlede antal modtagne målinger.
    printf("Modtagne maalinger: %d\n", sample_count);

    // Udskriver en overskrift til de første fem målinger.
    printf("\nDe foerste maalinger:\n");

    // Gennemgår de første fem målinger.
    // Hvis der er færre end fem målinger, vises kun dem, der findes.
    for (int i = 0; i < sample_count && i < 5; i++) {

        // Udskriver X-, Y- og Z-værdierne med tre decimaler.
        printf("X: %.3f  Y: %.3f  Z: %.3f\n",
               x[i], y[i], z[i]);
    }

    // Returnerer 0 for at angive, at programmet er afsluttet korrekt.
    return 0;
}
*/