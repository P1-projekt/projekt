#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>

// Antallet af målinger, som vi maksimalt kan gemme.
// Der er plads til 5000 målinger for hver akse.
#define MAX_INPUTS 5000

// Tre arrays, der gemmer accelerationsmålingerne fra MPU-6050.
double X[MAX_INPUTS];
double Y[MAX_INPUTS];
double Z[MAX_INPUTS];

// --------------------------------------------------
// DATA INPUT
// Modtager data fra Arduino via COM-porten.
// Gemmer X-, Y- og Z-værdier i separate arrays.
// --------------------------------------------------

int DataInput(double X[], double Y[], double Z[])
{

    // Opretter forbindelse til Arduinoens COM-port.
    // COM4 er den port, som Arduinoen er tilsluttet.
    HANDLE Serial = CreateFileA(
        "\\\\.\\COM4", // Arduinoens COM-port.
        GENERIC_READ,  // Vi skal kun modtage data.
        0,             // COM-porten må ikke deles med andre programmer.
        NULL,          // Standard sikkerhedsindstillinger.
        OPEN_EXISTING, // Åbner en eksisterende COM-port.
        0,             // Standardindstillinger.
        NULL           // Ingen alternativ filhåndtering.
    );

    if (Serial == INVALID_HANDLE_VALUE)
    {
        printf("Porten kunne ikke aabnes!\n");
        return -1;
    }

    // DCB indeholder indstillingerne for den serielle forbindelse.
    // {0} sørger for, at alle felter starter med værdien 0.
    DCB Settings = {0};

    // Angiver størrelsen på DCB-strukturen.
    // Windows bruger denne oplysning, når indstillingerne læses og ændres.
    Settings.DCBlength = sizeof(Settings);

    // Henter de nuværende indstillinger for COM-porten.
    GetCommState(Serial, &Settings);

    // Indstiller baud rate til 230400 bit pr. sekund.
    // Skal være den samme hastighed som i Arduino-koden.
    Settings.BaudRate = 230400;

    // Hver datapakke består af 8 databits.
    Settings.ByteSize = 8;

    // Der bruges 1 stopbit til at afslutte hvert tegn.
    Settings.StopBits = ONESTOPBIT;

    // Der bruges ingen paritetsbit til fejlkontrol.
    Settings.Parity = NOPARITY;

    // Forsøger at anvende de nye indstillinger på COM-porten.
    if (!SetCommState(Serial, &Settings))
    {
        printf("Kunne ikke konfigurere COM-porten\n");
        CloseHandle(Serial); // Lukker COM-porten, inden funktionen afsluttes.
        return -1;
    }

    // COMMTIMEOUTS bestemmer, hvor længe programmet venter på data.
    COMMTIMEOUTS Timeout = {0};

    // Maksimal ventetid mellem modtagne tegn i millisekunder.
    Timeout.ReadIntervalTimeout = 50;

    // Maksimal ekstra ventetid ved læsning i millisekunder.
    Timeout.ReadTotalTimeoutConstant = 50;

    // Anvender timeout-indstillingerne på COM-porten.
    if (!SetCommTimeouts(Serial, &Timeout))
    {
        printf("Kunne ikke indstille timeout\n");
        CloseHandle(Serial);
        return -1;
    }

    // Buffer til midlertidigt at modtage bytes fra Arduinoen.
    // ReadFile() læser data ind i denne buffer.
    char Buffer[128];

    // Buffer til at samle en hel tekstlinje fra Arduinoen.
    // Arduinoen sender én linje ad gangen, afsluttet med newline.
    char Line[128];

    // BytesRead fortæller, hvor mange bytes ReadFile() modtog.
    DWORD BytesRead;

    // Tæller antallet af gyldige målinger, der er gemt i arrays.
    int SampleCount = 0;

    // Holder styr på, hvor mange tegn der aktuelt er i line-bufferen.
    int LineLength = 0;

    // Bruges, hvis en modtaget linje bliver for lang til line-bufferen.
    // I så fald ignoreres resten af linjen.
    int DiscardLine = 0;

    // Informerer brugeren om, at programmet venter på data fra Arduinoen.
    printf("Venter paa data\n");

    // Fortsætter med at modtage data, indtil vi har nået den maksimale
    // kapacitet i arrays eller modtaget afslutningssignalet END.
    while (SampleCount < MAX_INPUTS)
    {

        // Forsøger at læse op til 128 bytes fra Arduinoens COM-port.
        // BytesRead fortæller, hvor mange bytes der faktisk blev modtaget.
        if (!ReadFile(Serial, Buffer, sizeof(Buffer), &BytesRead, NULL))
        {
            printf("Fejl ved modtagelse af data\n");
            CloseHandle(Serial);
            return -1;
        }

        // Gennemgår alle de bytes, som netop er modtaget.
        // En ReadFile()-læsning indeholder ikke nødvendigvis hele linjer.
        for (DWORD i = 0; i < BytesRead; i++)
        {

            // Kontrollerer, om den aktuelle byte er newline ('\n').
            // Det betyder, at en hel linje er modtaget.
            if (Buffer[i] == '\n')
            {

                // Behandler kun linjen, hvis den ikke allerede er blevet
                // markeret til at blive ignoreret.
                if (!DiscardLine)
                {

                    // Tilføjer '\0' for at gøre tegnene til en C-tekststreng.
                    Line[LineLength] = '\0';

                    // Fjerner eventuelt carriage return ('\r') fra linjen.
                    // Arduinoens linjeskift kan bestå af både \r og \n.
                    Line[strcspn(Line, "\r")] = '\0';

                    // Kontrollerer, om Arduinoen har sendt afslutningssignalet.
                    // END betyder, at målingen er færdig.
                    if (strcmp(Line, "END") == 0)
                    {
                        goto Finished;
                    }

                    // Ignorerer START og en eventuel CSV-overskrift.
                    // Tomme linjer ignoreres også.
                    // Kun andre linjer undersøges som mulige målinger.
                    if (strcmp(Line, "START") != 0 &&
                        strcmp(Line, "X,Y,Z") != 0 &&
                        LineLength > 0)
                    {

                        // Midlertidige variabler til de tre accelerationsværdier.
                        double TempX, TempY, TempZ;

                        // Forsøger at læse tre kommaseparerede tal fra linjen.
                        // %lf bruges til at læse double-værdier.
                        // sscanf() returnerer antallet af værdier, der blev læst.
                        if (sscanf(Line, "%lf,%lf,%lf",
                                   &TempX, &TempY, &TempZ) == 3)
                        {

                            // Gemmer X-, Y- og Z-værdierne i deres respektive arrays.
                            X[SampleCount] = TempX;
                            Y[SampleCount] = TempY;
                            Z[SampleCount] = TempZ;

                            // Øger antallet af gemte målinger med én.
                            SampleCount++;
                        }
                    }
                }

                // Nulstiller linjens længde, så næste linje kan begynde.
                LineLength = 0;

                // Nulstiller flaget, så næste linje kan behandles.
                DiscardLine = 0;
            }

            // Hvis den aktuelle byte ikke er newline, tilføjes den til linjen.
            else
            {

                // Tilføjer kun tegn, hvis linjen ikke allerede er for lang.
                if (!DiscardLine)
                {

                    // Kontrollerer, at der stadig er plads i line-bufferen.
                    // Der reserveres én plads til afsluttende '\0'.
                    if (LineLength < sizeof(Line) - 1)
                    {

                        // Tilføjer den modtagne byte til den aktuelle linje.
                        Line[LineLength] = Buffer[i];

                        // Øger linjens længde med én.
                        LineLength++;
                    }

                    // Hvis linjen er for lang, ignoreres resten af den.
                    else
                    {
                        DiscardLine = 1;
                    }
                }
            }
        }
    }
    // Programmet fortsætter hertil, når Arduinoen har sendt END,
    // eller når det maksimale antal målinger er nået.
    Finished:

    // Lukker COM-porten og frigiver Windows' ressourcer.
    CloseHandle(Serial);

    // Returnerer antallet af gyldige målinger til main().
    return SampleCount;
}
