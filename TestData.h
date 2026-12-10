// ------------------------------------------------------
// AI-Genereret
// Alt på denne side er genereret med kunstig
// intellegens og anvendes til generere tilfældig
// data til at teste vores anden software.
//
// ------------------------------------------------------

#ifndef DUMMY_DATA_H
#define DUMMY_DATA_H

#include <stdlib.h>
#include <math.h>

#define DUMMY_SAMPLE_COUNT 5000
#define DUMMY_SAMPLE_RATE 500.0

static inline void GenerateDummyData(double *X, double *Y, double *Z)
{
    for (int i = 0; i < DUMMY_SAMPLE_COUNT; i++)
    {
        double t = i / DUMMY_SAMPLE_RATE;

        // Random noise
        double NoiseX = (double)rand() / RAND_MAX - 0.5;
        double NoiseY = (double)rand() / RAND_MAX - 0.5;
        double NoiseZ = (double)rand() / RAND_MAX - 0.4;

        // Simulated acceleration
        X[i] = 0.8 * sin(20.0 * t) + NoiseX;
        Y[i] = 0.5 * sin(15.0 * t) + NoiseY;
        Z[i] = 9.81 + 1.2 * sin(25.0 * t) + NoiseZ;

        // Simulated bumps
        if (i % 750 == 0 && i != 0)
        {
            X[i] += 2.0;
            Y[i] += 1.5;
            Z[i] += 5.0;
        }
    }
}

#endif