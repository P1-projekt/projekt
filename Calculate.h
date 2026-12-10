#include <stdio.h>
#include <math.h>

#define GRAVITATIONAL_ACCELERATION 9.80665

int CalculateRMSAndVDV(const int SampleSize, double DataPerSecond,
                       const double x[SampleSize],
                       const double y[SampleSize],
                       const double z[SampleSize],
                       double *pRMS_x, double *pRMS_y, double *pRMS_z,
                       double *pVDV_x, double *pVDV_y, double *pVDV_z)
{
    // Calculations for RMS
    double RMS_Factor = 1.0 / SampleSize;

    double RMS_SigmaPow2_x = 0;
    double RMS_SigmaPow2_y = 0;
    double RMS_SigmaPow2_z = 0;

    // Subtract gravity from the Z-axis, as the sensor
    // does not do it automatically
    for (int i = 0; i < SampleSize; i++)
    {
        RMS_SigmaPow2_x += pow(x[i], 2);
        RMS_SigmaPow2_y += pow(y[i], 2);
        RMS_SigmaPow2_z += pow(z[i] - GRAVITATIONAL_ACCELERATION, 2);
    }

    // Results RMS
    *pRMS_x = sqrt(RMS_SigmaPow2_x * RMS_Factor);
    *pRMS_y = sqrt(RMS_SigmaPow2_y * RMS_Factor);
    *pRMS_z = sqrt(RMS_SigmaPow2_z * RMS_Factor);

    // Calculations for VDV
    double VDV_SigmaPow4_x = 0;
    double VDV_SigmaPow4_y = 0;
    double VDV_SigmaPow4_z = 0;

    double VDV_Factor = 1 / DataPerSecond;

    for (int i = 0; i < SampleSize; i++)
    {
        VDV_SigmaPow4_x += pow(x[i], 4);
        VDV_SigmaPow4_y += pow(y[i], 4);
        VDV_SigmaPow4_z += pow(z[i] - GRAVITATIONAL_ACCELERATION, 4);
    }

    // Results VDV
    *pVDV_x = pow(VDV_SigmaPow4_x * VDV_Factor, (0.25));
    *pVDV_y = pow(VDV_SigmaPow4_y * VDV_Factor, (0.25));
    *pVDV_z = pow(VDV_SigmaPow4_z * VDV_Factor, (0.25));

    return 0;
}
