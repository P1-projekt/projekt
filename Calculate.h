#include <stdio.h>
#include <math.h>

#define GRAVITATIONAL_ACCELERATION 9.80665

/** 
    Calculates and returns weight values

    @param SampleSize length of sample aryes 
    @param DataPerSecond Sequence of measurements per second
    @param x Input data from the x axis 
    @param y Input data from the y axis 
    @param z Input data from the z axis 
    @param pRMS_x Weighted RMS calculation from input array x
    @param pRMS_y Weighted RMS calculation from input array y
    @param pRMS_z Weighted RMS calculation from input array z
    @param pVDV_x Weighted VDV calculation from input array x
    @param pVDV_y Weighted VDV calculation from input array y
    @param pVDV_z Weighted VDV calculation from input array z minus gravitational acceleration
    
*/
int CalculateRMSAndVDV(const int SampleSize, double DataPerSecond,
                       const double x[SampleSize],
                       const double y[SampleSize],
                       const double z[SampleSize],
                       double *pRMS_x, double *pRMS_y, double *pRMS_z,
                       double *pVDV_x, double *pVDV_y, double *pVDV_z){

// -- Calculations for RMS
    // Calculate the sum of array values x,y,z power of the 2
    double RMS_SigmaPow2_x = 0;
    double RMS_SigmaPow2_y = 0;
    double RMS_SigmaPow2_z = 0;
    for (int i = 0; i < SampleSize; i++)
    {
        // Calculat the sum of RMS values power of 2
        RMS_SigmaPow2_x += pow(x[i], 2); 
        RMS_SigmaPow2_y += pow(y[i], 2); 
        RMS_SigmaPow2_z += pow(z[i] - GRAVITATIONAL_ACCELERATION, 2); // Subtract gravity from the Z-axis, as the sensor does not do it automatically
    }

    // For mathematical calculation
    double RMS_Factor = 1.0 / SampleSize;

// -- Results RMS
    // Calculates the output of variabl x,y,z as the square root of the sum multiplied by the RMS_factor
    *pRMS_x = sqrt(RMS_SigmaPow2_x * RMS_Factor); 
    *pRMS_y = sqrt(RMS_SigmaPow2_y * RMS_Factor);
    *pRMS_z = sqrt(RMS_SigmaPow2_z * RMS_Factor);

//-- Calculations for VDV
    // Calculate the sum of array values x,y,z power of the 4
    double VDV_SigmaPow4_x = 0;
    double VDV_SigmaPow4_y = 0;
    double VDV_SigmaPow4_z = 0;
    for (int i = 0; i < SampleSize; i++)
    {
        // Calculat the sum of VDV values power of 4
        VDV_SigmaPow4_x += pow(x[i], 4);
        VDV_SigmaPow4_y += pow(y[i], 4);
        VDV_SigmaPow4_z += pow(z[i] - GRAVITATIONAL_ACCELERATION, 4); // Subtract gravity from the Z-axis, as the sensor does not do it automatically
    }

    //For mathematical calculation
    double VDV_Factor = 1 / DataPerSecond; 

//-- Results VDV
    // Calculates the VDV output as the fourth root of the sum of the fourth-power values multiplied by the VDV_factor 
    *pVDV_x = pow(VDV_SigmaPow4_x * VDV_Factor, (0.25));
    *pVDV_y = pow(VDV_SigmaPow4_y * VDV_Factor, (0.25));
    *pVDV_z = pow(VDV_SigmaPow4_z * VDV_Factor, (0.25));

    return 0;
}

/**
   Test data against expected data results 

    @param input_amount length of sample aryes 
    @param vs Sequence of measurements per second 
    @param x Input data from the x axis
    @param y Input data from the y axis
    @param z Input data from the z axis
    @param expected_rms_x The expected value of rms_x
    @param expected_rms_y The expected value of rms_y
    @param expected_rms_z The expected value of rms_z
    @param expected_vdv_x The expected value of vdv_x
    @param expected_vdv_y The expected value of vdv_y
    @param expected_vdv_z The expected value of vdv_z 
    @return Returns the number of errors found.

 */
int test_calculations(const int input_amount, double vs,
                      const double x[input_amount], const double y[input_amount], const double z[input_amount],
                      double expected_rms_x, double expected_rms_y, double expected_rms_z,
                      double expected_vdv_x, double expected_vdv_y, double expected_vdv_z){    

    // Sets used variables 
    int fails = 0;
    double rms_pk_x = 0;
    double rms_pk_y = 0;
    double rms_pk_z = 0;
    double vdv_pk_x = 0;
    double vdv_pk_y = 0;
    double vdv_pk_z = 0;

    //Runs calculations and sets the values to the results
    calculate(input_amount, vs,
                x, y, z, 
                &rms_pk_x, &rms_pk_y, &rms_pk_z, 
                &vdv_pk_x, &vdv_pk_y, &vdv_pk_z);

    //We set a tolerance of six decimal places because the number of bits we receive and expected can vary, we therefore only look at the first six decimal places.
    double tol = 1e-6;

    //If the difference between the two values is smaller than the tolerance, the condition is true. 
    // We use ! to check if the condition is false. If it is false, we print both values and increase fails by 1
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


    total_fails += test_calculations((sizeof(phantom_x_2)/sizeof(double)), vs,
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