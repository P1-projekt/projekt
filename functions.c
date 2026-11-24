#include <stdio.h>
#include <math.h>

#define max_inputs 100


double* rms_pk_x;
double* rms_pk_y;
double* rms_pk_z;
double* vdv_pk_x;
double* vdv_pk_y;
double* vdv_pk_z;

void data_input(double inp[], double* x[], double* y[], double* z[]){
    /*
    CSV FIL:    {2, 5, 6, 8, 5, 3, 2, 4, 6, 8, 9, 4, 5, 9}

    X-VALUE:    {2, 8, }
    Y-VALUE:    {5, 5, }
    Z-VALUE:    {6, 3, }
 */
}






//RMS: Root Mean Square
//VDV: Vibration Dose Value
void calculate(double x[max_inputs], double y[max_inputs], double z[max_inputs], double* rms_pk_x, double* rms_pk_y, double* rms_pk_z, double* vdv_pk_x, double* vdv_pk_y, double* vdv_pk_z){

    int N = max_inputs/3;

    double sigma_rms_x = 0;
    double sigma_rms_y = 0;
    double sigma_rms_z = 0;

    double sigma_vdv_x = 0;
    double sigma_vdv_y = 0;
    double sigma_vdv_z = 0;

    for (int i = 0; i < N; i++){
        sigma_rms_x += (x[i] * x[i]);
        sigma_rms_y += (y[i] * y[i]);
        sigma_rms_z += (z[i] * z[i]);
    }
    
    *rms_pk_x = sqrt(sigma_rms_x / N);
    *rms_pk_y = sqrt(sigma_rms_y / N);
    *rms_pk_z = sqrt(sigma_rms_z / N);

    sigma_vdv_x = sigma_rms_x * sigma_rms_x;
    sigma_vdv_y = sigma_rms_y * sigma_rms_y;
    sigma_vdv_z = sigma_rms_z * sigma_rms_z;

    *vdv_pk_x = pow(sigma_vdv_x, (1/4));
    *vdv_pk_y = pow(sigma_vdv_y, (1/4));
    *vdv_pk_z = pow(sigma_vdv_z, (1/4));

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
