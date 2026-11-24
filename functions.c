#include <stdio.h>
#include <math.h>



<<<<<<< Updated upstream
=======
double* rms_pk_x;
double* rms_pk_y;
double* rms_pk_z;
double* vdv_pk_x;
double* vdv_pk_y;
double* vdv_pk_z;
>>>>>>> Stashed changes

void data_input(double inp[], double* x[], double* y[], double* z[]){
    /*
    CSV FIL:    {2, 5, 6, 8, 5, 3, 2, 4, 6, 8, 9, 4, 5, 9}

    X-VALUE:    {2, 8, }
    Y-VALUE:    {5, 5, }
    Z-VALUE:    {6, 3, }
 */
}


<<<<<<< Updated upstream


void calculate(double x[], double y[], double z[], double* rms_pk_x, double* rms_pk_y, double* rms_pk_z, double* vdv_pk_x, double* vdv_pk_y, double* vdv_pk_z){


    //SEJ matematisk FORMEL
=======
//RMS: Root Mean Square
//VDV: Vibration Dose Value
void calculate(double x[max_inputs], double y[max_inputs], double z[max_inputs], double* rms_pk_x, double* rms_pk_y, double* rms_pk_z, double* vdv_pk_x, double* vdv_pk_y, double* vdv_pk_z){

    int N = max_inputs/3;

    double sigma_rms_x = 0;
    double sigma_rms_y = 0;
    double sigma_rms_z = 0;

    for (int i = 0; i < N; i++){
        sigma_rms_x += (x[i] * x[i]);
        sigma_rms_y += (y[i] * y[i]);
        sigma_rms_z += (z[i] * z[i]);
    }
    
    *rms_pk_x = sqrt(sigma_rms_x / N);
    *rms_pk_y = sqrt(sigma_rms_y / N);
    *rms_pk_z = sqrt(sigma_rms_z / N);
>>>>>>> Stashed changes


}


void display(){

    //grænseværdier

    //k-værdier

    //graph

    //vælg    

}



int main(void){


}


double vdv_formel(double a){

}
