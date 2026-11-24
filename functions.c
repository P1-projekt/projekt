#include <stdio.h>
#include <windows.h>

#define max_inputs 10000

double inp[max_inputs];
double x[max_inputs / 3];
double y[max_inputs / 3];
double z[max_inputs / 3];

double rms_pk_x;
double rms_pk_y;
double rms_pk_z;
double vdv_pk_x;
double vdv_pk_y;
double vdv_pk_z;

int data_input(double inp[], double* x[], double* y[], double* z[]){
    //Input
    //SERIAL INPUT
    HANDLE serial;

    serial = CreateFileA("\\\\.\\COM4",
                     GENERIC_READ,  // Vi skal kun læse data
                     0,             // COM-porten må ikke deles med andre programmer
                     NULL,          // Standard sikkerhedsindstillinger
                     OPEN_EXISTING, // Åbner en eksisterende COM-port
                     0,             // Standard indstillinger
                     NULL);         // Ingen alternativ filhåndtering

    if (serial == INVALID_HANDLE_VALUE) {
        printf("Porten kunne ikke aabnes, lukker programmet nu \n");
        return 0;
    }

    DCB settings = {0};
    settings.DCBlength = sizeof(settings);

    GetCommState(serial, &settings);

    settings.BaudRate = CBR_230400;
    settings.ByteSize = 8;
    settings.StopBits = ONESTOPBIT;
    settings.Parity = NOPARITY;

    if (!SetCommState(serial, &settings)) {
        printf("Kunne ikke konfiguere COM-porten \n");
        CloseHandle(serial);
        return 0;
    }

    char buffer[128];

    DWORD BytesRead;
    int sample_count = 0;

    //Output
    //x, y, z



    /*
    CSV FIL:    {2, 5, 6, 8, 5, 3, 2, 4, 6, 8, 9, 4, 5, 9}

    X-VALUE:    {2, 8, }
    Y-VALUE:    {5, 5, }
    Z-VALUE:    {6, 3, }
 */
}


//RMS: Root Mean Square
//VDV: Vibration Dose Value
void calculate(double x[], double y[], double z[], double* rms_pk_x, double* rms_pk_y, double* rms_pk_z, double* vdv_pk_x, double* vdv_pk_y, double* vdv_pk_z){

    //SEJ matematisk FORMEL

}


void display(double rms_pk_x, double rms_pk_y, double rms_pk_z, double vdv_pk_x, double vdv_pk_y, double vdv_pk_z){

    //grænseværdier

    //k-værdier

    //graph

    //vælg

}



int main(void){

    return 0;
}


