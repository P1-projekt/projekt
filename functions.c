#include <stdio.h>
#include <math.h>

#define max_inputs 12
#define solo_array_inputs max_inputs/3
int test_calculations(const int input_amount, double vs,
                      const double x[input_amount], const double y[input_amount], const double z[input_amount],
                      double expected_rms_x, double expected_rms_y, double expected_rms_z,
                      double expected_vdv_x, double expected_vdv_y, double expected_vdv_z);
void test_cases();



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
void calculate(const int input_amount, double vs,
                const double x[input_amount], const double y[input_amount], const double z[input_amount], 
                double* rms_pk_x, double* rms_pk_y, double* rms_pk_z, 
                double* vdv_pk_x, double* vdv_pk_y, double* vdv_pk_z){

    //RMS Function
    //rms_func := a -> sqrt( (1/N) * add(a[i]^2, i = 1..N) ):

    double N = input_amount;

    double value_1 = 1/N; 

    double rms_sigma_pow2_x = 0;
    double rms_sigma_pow2_y = 0;
    double rms_sigma_pow2_z = 0;

    for (int i = 0; i < N; i++){
        rms_sigma_pow2_x += pow(x[i], 2);
        rms_sigma_pow2_y += pow(y[i], 2);
        rms_sigma_pow2_z += pow(z[i], 2);
    }

    *rms_pk_x = sqrt(rms_sigma_pow2_x * value_1);
    *rms_pk_y = sqrt(rms_sigma_pow2_y * value_1);
    *rms_pk_z = sqrt(rms_sigma_pow2_z * value_1);



    double vdv_sigma_pow4_x = 0;
    double vdv_sigma_pow4_y = 0;
    double vdv_sigma_pow4_z = 0;

    double value_2 = 1/vs;

    for (int i = 0; i < N; i++){
        vdv_sigma_pow4_x += pow(x[i], 4);
        vdv_sigma_pow4_y += pow(y[i], 4);
        vdv_sigma_pow4_z += pow(z[i], 4);
    }


    *vdv_pk_x = pow(vdv_sigma_pow4_x * value_2, (0.25));
    *vdv_pk_y = pow(vdv_sigma_pow4_y * value_2, (0.25));
    *vdv_pk_z = pow(vdv_sigma_pow4_z * value_2, (0.25));

    return;
}







void display(){

    //grænseværdier

    //k-værdier

    //graph

    //vælg    

}



int main(void){
    test_cases();
}


int test_calculations(const int input_amount, double vs,
                      const double x[input_amount], const double y[input_amount], const double z[input_amount],
                      double expected_rms_x, double expected_rms_y, double expected_rms_z,
                      double expected_vdv_x, double expected_vdv_y, double expected_vdv_z){    
    
    int fails = 0;

    double rms_pk_x = 0;
    double rms_pk_y = 0;
    double rms_pk_z = 0;
    double vdv_pk_x = 0;
    double vdv_pk_y = 0;
    double vdv_pk_z = 0;

    calculate(input_amount, vs,
                x, y, z, 
                &rms_pk_x, &rms_pk_y, &rms_pk_z, 
                &vdv_pk_x, &vdv_pk_y, &vdv_pk_z);


    double tol = 1e-6;

    if (!(fabs(rms_pk_x - expected_rms_x) < tol)){
        printf("RMS_x: FEJL!!\nActual:   %lf\nExpected: %lf\n\n", rms_pk_x, expected_rms_x);
        fails++;
    }

    if (!(fabs(rms_pk_y - expected_rms_y) < tol)){
        printf("RMS_y: FEJL!!\nActual:   %lf\nExpected: %lf\n\n", rms_pk_y, expected_rms_y);
        fails++;
    }

    if (!(fabs(rms_pk_z - expected_rms_z) < tol)){
        printf("RMS_z: FEJL!!\nActual:   %lf\nExpected: %lf\n\n", rms_pk_z, expected_rms_z);
        fails++;
    }


    if (!(fabs(vdv_pk_x - expected_vdv_x) < tol)){
        printf("VDV_x: FEJL!!\nActual:   %lf\nExpected: %lf\n\n", vdv_pk_x, expected_vdv_x);
        fails++;
    }

    if (!(fabs(vdv_pk_y - expected_vdv_y) < tol)){
        printf("VDV_y: FEJL!!\nActual:   %lf\nExpected: %lf\n\n", vdv_pk_y, expected_vdv_y);
        fails++;
    }

    if (!(fabs(vdv_pk_z - expected_vdv_z) < tol)){
        printf("VDV_z: FEJL!!\nActual:   %lf\nExpected: %lf\n\n", vdv_pk_z, expected_vdv_z);
        fails++;
    }

    return fails;
}


void test_cases(){
    
    int total_fails = 0;
    
    //TEST 1
    double vs = 1000;

    double phantom_x_1[] = {0.124,  0.218,  -0.156};
    double phantom_y_1[] = {-0.083, -0.145, 0.092};
    double phantom_z_1[] = {9.742,  9.891,  9.654};
 
    double rms_expected_phantom_x_1 = 0.1705246805;
    double rms_expected_phantom_y_1 = 0.1101181184;
    double rms_expected_phantom_z_1 = 9.762823379;

    double vdv_expected_phantom_x_1 = 0.04191707212;
    double vdv_expected_phantom_y_1 = 0.02736965995;
    double vdv_expected_phantom_z_1 = 2.285069763;


    total_fails += test_calculations((sizeof(phantom_x_1)/sizeof(double)), vs,
                      phantom_x_1, phantom_y_1, phantom_z_1,
                      rms_expected_phantom_x_1, rms_expected_phantom_y_1, rms_expected_phantom_z_1,
                      vdv_expected_phantom_x_1, vdv_expected_phantom_y_1, vdv_expected_phantom_z_1);
    //-------------------------------------------------------------------------------------------------------------



    //TEST 2
    vs = 1000;

    double phantom_x_2[] = {0.341,    -0.287,     0.192,      -0.095};
    double phantom_y_2[] = {-0.201,   0.176,      -0.112,     0.064};
    double phantom_z_2[] = {10.124,   9.532,      10.231,     9.813};

    double rms_expected_phantom_x_2 = 0.2472544236;
    double rms_expected_phantom_y_2 = 0.1483382958;
    double rms_expected_phantom_z_2 = 9.928780514;

    double vdv_expected_phantom_x_2 = 0.06828832884;
    double vdv_expected_phantom_y_2 = 0.04078105275;
    double vdv_expected_phantom_z_2 = 2.498837556;


    total_fails += test_calculations(4, vs,
                      phantom_x_2, phantom_y_2, phantom_z_2,
                      rms_expected_phantom_x_2, rms_expected_phantom_y_2, rms_expected_phantom_z_2,
                      vdv_expected_phantom_x_2, vdv_expected_phantom_y_2, vdv_expected_phantom_z_2);
    //-------------------------------------------------------------------------------------------------------------





    //TEST 3
    vs = 1000;

    double phantom_x_3[] = {0.405,  -0.231,  0.167};
    double phantom_y_3[] = {-0.238, 0.153, -0.097};
    double phantom_z_3[] = {10.342,  9.621,  9.95};
 
    double rms_expected_phantom_x_3 = 0.2859341416;
    double rms_expected_phantom_y_3 = 0.1726866140;
    double rms_expected_phantom_z_3 = 9.975354714;

    double vdv_expected_phantom_x_3 = 0.07433263757;
    double vdv_expected_phantom_y_3 = 0.04428183313;
    double vdv_expected_phantom_z_3 = 2.336619509;


    total_fails += test_calculations((sizeof(phantom_x_3)/sizeof(double)), vs,
                      phantom_x_3, phantom_y_3, phantom_z_3,
                      rms_expected_phantom_x_3, rms_expected_phantom_y_3, rms_expected_phantom_z_3,
                      vdv_expected_phantom_x_3, vdv_expected_phantom_y_3, vdv_expected_phantom_z_3);
    //-------------------------------------------------------------------------------------------------------------


    
    if (total_fails == 0){
        printf("TESTS ran with SUCCESS!");
    } else {
        printf("FAILED! %d: errors", total_fails);
    }
}