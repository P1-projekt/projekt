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

