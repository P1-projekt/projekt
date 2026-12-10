#include "raylib.h"
#include <stdio.h>
#include <math.h>
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define NOUSER
#include "Input_handler.h"
#include "functions.h"
#include "DUMMY_DATA.h"

// Functions
#define OUT_OF_RANGE(number) (number <= 0 || number > 100)

// Numbers
#define ROUNDNESS_EDGE 0.05f
#define LINES_EDGE 50
#define DATA_PER_SECOND 500.0
#define DASH_SIZE 4
#define DASH_LENGTH 2
#define MONITOR_USED_PERCENTAGE 0.75
#define LINE_THICKNESS 2.5f
#define EAV_RMS 0.5
#define ELV_RMS 1.15
#define EAV_VDV 9.1
#define ELV_VDV 21.0
#define DOT_RADIUS PercentToPixelsHeight(1)

// Hvis sat til 1 generes noget tilfældig dummy data hvis man vil teste softwaren uden sensor. ved 0 kører programmet kun med sensor tilknyttet
#define TEST_MODE 1

// Struct used to define sizes in pixels
struct pixelSize
{
    int Width;
    int Height;
};

// Struct used to define positions in pixels
struct pixelPosition
{
    int x;
    int y;
};

double VDVX;
double VDVY;
double VDVZ;

double RMSX;
double RMSY;
double RMSZ;

typedef struct pixelSize pixelSize;
typedef struct pixelPosition pixelPosition;

// Prototypes
void ProgramSetup(pixelSize *ProgramSize);
void DrawShapes(double x[], double y[], double z[], int sample_size);
void DrawTextTitles(void);
void DrawBackgroundShapes(void);
void DrawGraph(double x[], double y[], double z[], int sample_size);
int PercentToPixelsHeight(int Percent);
int PercentToPixelsWidth(int Percent);
double HighestNumberInArray(double *AccelerationArray, int NumberOfElementsInArray);
void DisplayVDVAndRMS(void);
Color IsValueExceeded(double Value, double ELV, double EAV);

int main(void)
{
    int sample_size;

    if (TEST_MODE)
    {
        sample_size = 5000;
        GenerateDummyData(x, y, z);
    }
    else
    {
        sample_size = data_input(x, y, z);
    }

    calculate(MAX_INPUTS, frekvens, x, y, z,
              &RMSX, &RMSY, &RMSZ, &VDVX, &VDVY, &VDVZ);

    // Struct to define the size of program
    pixelSize ProgramSize;
    ProgramSetup(&ProgramSize);

    DrawShapes(x, y, z, sample_size);

    CloseWindow();
    return 0;
}

void ProgramSetup(pixelSize *ProgramSize)
{
    pixelSize MonitorSize;
    pixelPosition CenterProgramPosition;
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    // Initializes a window
    InitWindow(1, 1, "Resultater");
    int usr_monitor = GetCurrentMonitor();

    MonitorSize.Height = GetMonitorHeight(usr_monitor);
    MonitorSize.Width = GetMonitorWidth(usr_monitor);

    if (!MonitorSize.Width || !MonitorSize.Height)
    {
        perror("Fejl i registrering af monitor");
        CloseWindow();
        return;
    }

    // Resizes the program to 75% monitor height and width
    ProgramSize->Width = MonitorSize.Width * MONITOR_USED_PERCENTAGE;
    ProgramSize->Height = MonitorSize.Height * MONITOR_USED_PERCENTAGE;
    SetWindowSize(ProgramSize->Width, ProgramSize->Height);
    SetTargetFPS(30);
    // Centers program position
    CenterProgramPosition.x = (MonitorSize.Width - ProgramSize->Width) / 2;
    CenterProgramPosition.y = (MonitorSize.Height - ProgramSize->Height) / 2;
    SetWindowPosition(CenterProgramPosition.x, CenterProgramPosition.y);

    return;
}

void DrawShapes(double x[], double y[], double z[], int sample_size)
{
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        DrawBackgroundShapes();
        DrawGraph(x, y, z, sample_size);
        DrawTextTitles();
        DisplayVDVAndRMS();

        EndDrawing();
    }
}

void DrawBackgroundShapes(void)
{
    Rectangle Graph = {PercentToPixelsWidth(2), PercentToPixelsHeight(9), PercentToPixelsWidth(96), PercentToPixelsHeight(40)};
    Rectangle RMS = {PercentToPixelsWidth(2), PercentToPixelsHeight(51), PercentToPixelsWidth(47), PercentToPixelsHeight(48)};
    Rectangle VDV = {PercentToPixelsWidth(51), PercentToPixelsHeight(51), PercentToPixelsWidth(47), PercentToPixelsHeight(48)};

    // Graph for raw input
    DrawRectangleRounded(Graph, ROUNDNESS_EDGE, LINES_EDGE, LIGHTGRAY);

    // Box for RMS
    DrawRectangleRounded(RMS, ROUNDNESS_EDGE, LINES_EDGE, LIGHTGRAY);

    // Box for VDV
    DrawRectangleRounded(VDV, ROUNDNESS_EDGE, LINES_EDGE, LIGHTGRAY);
    return;
}

void DrawGraph(double x[], double y[], double z[], int sample_size)
{
    // Graph x and y lines
    Vector2 LeftGraphStart = {PercentToPixelsWidth(9), PercentToPixelsHeight(44)};
    Vector2 UpwardEnd = {PercentToPixelsWidth(9), PercentToPixelsHeight(11)};
    Vector2 RightGraphEnd = {PercentToPixelsWidth(96), PercentToPixelsHeight(44)};
    Vector2 CenterLeft = {PercentToPixelsWidth(9), PercentToPixelsHeight(27)};
    Vector2 CenterRight = {PercentToPixelsWidth(96), PercentToPixelsHeight(27)};
    DrawLineEx(LeftGraphStart, UpwardEnd, 2.0f, BLACK);
    DrawLineEx(LeftGraphStart, RightGraphEnd, 2.0f, BLACK);
    DrawLineDashed(CenterLeft, CenterRight, DASH_SIZE, DASH_LENGTH, BLACK);

    // Dummy datapoints
    // double *AccelerationX = x;
    // double *AccelerationY = y;
    // double *AccelerationZ = z;

    // Finds the number of element in the acceleration arrays
    int NumberOfElementsInArray = sample_size;

    // Initializes a array to store the values in x (or t) axes, ex. 0.001, 0.002 .. etc.
    double T_Axes[NumberOfElementsInArray];

    // The last time unit, equals to the last element in the array
    double MaxTime = (NumberOfElementsInArray - 1) / DATA_PER_SECOND;

    // The highest acceleration unit.
    double MaxAccelerationX = HighestNumberInArray(x, NumberOfElementsInArray);
    double MaxAccelerationY = HighestNumberInArray(y, NumberOfElementsInArray);
    double MaxAccelerationZ = HighestNumberInArray(z, NumberOfElementsInArray);

    // double MinAcceleration = LowestNumberInArray(AccelerationX, NumberOfElementsInArray);

    Vector2 DataPointX[NumberOfElementsInArray];
    Vector2 DataPointY[NumberOfElementsInArray];
    Vector2 DataPointZ[NumberOfElementsInArray];

    // Height and Width of graph area. Used to determined range area.
    double GraphWidth = RightGraphEnd.x - LeftGraphStart.x;
    double GraphHeight = LeftGraphStart.y - UpwardEnd.y;

    // Assigns the x and y value for each point and converts the position to pixels.
    for (int i = 0; i < NumberOfElementsInArray; i++)
    {
        T_Axes[i] = i / DATA_PER_SECOND;

        DataPointX[i].x = LeftGraphStart.x + (T_Axes[i] / MaxTime) * GraphWidth;
        DataPointY[i].x = LeftGraphStart.x + (T_Axes[i] / MaxTime) * GraphWidth;
        DataPointZ[i].x = LeftGraphStart.x + (T_Axes[i] / MaxTime) * GraphWidth;

        DataPointX[i].y = (LeftGraphStart.y - GraphHeight / 2) - (x[i] / MaxAccelerationX) * (GraphHeight / 2);
        DataPointY[i].y = (LeftGraphStart.y - GraphHeight / 2) - (y[i] / MaxAccelerationY) * (GraphHeight / 2);
        DataPointZ[i].y = (LeftGraphStart.y - GraphHeight / 2) - (z[i] / MaxAccelerationZ) * (GraphHeight / 2);
    }

    for (int j = 0; j < NumberOfElementsInArray - 1; j++)
    {
        DrawLineEx(DataPointX[j], DataPointX[j + 1], LINE_THICKNESS, BLUE);
        DrawLineEx(DataPointY[j], DataPointY[j + 1], LINE_THICKNESS, ORANGE);
        DrawLineEx(DataPointZ[j], DataPointZ[j + 1], LINE_THICKNESS, BROWN);
    }

    DrawText(TextFormat("Tid (s): %.3lf", MaxTime + 0.001), PercentToPixelsWidth(90), PercentToPixelsHeight(46), PercentToPixelsHeight(2), BLACK);
    DrawText(TextFormat("(m/s^2):\nx = %.3lf\ny = %.3lf\nz = %.3lf", MaxAccelerationX, MaxAccelerationY, MaxAccelerationZ),
             PercentToPixelsWidth(3), PercentToPixelsHeight(11), PercentToPixelsHeight(2), BLACK);

    return;
}

int PercentToPixelsHeight(int Percent)
{
    if (OUT_OF_RANGE(Percent))
    {
        perror("Procent er ikke i range 1 .. 100");
        return 0;
    }

    return (GetScreenHeight() * Percent) / 100;
}

int PercentToPixelsWidth(int Percent)
{
    if (OUT_OF_RANGE(Percent))
    {
        perror("Procent er ikke i range 1 .. 100");
        return 0;
    }

    return (GetScreenWidth() * Percent) / 100;
}

void DrawTextTitles(void)
{
    // Titles on dashboard top left corner type shit
    DrawText("Vibrationsanalyse", PercentToPixelsWidth(2), PercentToPixelsHeight(2), PercentToPixelsHeight(3), BLACK);
    DrawText("Dashboard for analyse af RMS & VDV", PercentToPixelsWidth(2), PercentToPixelsHeight(6), PercentToPixelsHeight(2), BLACK);

    // Graph text
    DrawText("X = Blå, Y = Orange, Z = Brun", PercentToPixelsWidth(9), PercentToPixelsHeight(46), PercentToPixelsHeight(2), BLACK);

    // Titles on bottom boxes
    DrawText("RMS", PercentToPixelsWidth(3), PercentToPixelsHeight(52), PercentToPixelsHeight(3), BLACK);
    DrawText("VDV", PercentToPixelsWidth(52), PercentToPixelsHeight(52), PercentToPixelsHeight(3), BLACK);

    // Limit values
    DrawText("EAV > 9.1 | ELV > 21.0", PercentToPixelsWidth(52), PercentToPixelsHeight(56), PercentToPixelsHeight(2), BLACK);
    DrawText("EAV > 0.5 | ELV > 1.15", PercentToPixelsWidth(3), PercentToPixelsHeight(56), PercentToPixelsHeight(2), BLACK);

    // x, y and z for RMS
    DrawText("X:", PercentToPixelsWidth(3), PercentToPixelsHeight(61), PercentToPixelsHeight(3), BLACK);
    DrawText("Y:", PercentToPixelsWidth(3), PercentToPixelsHeight(76), PercentToPixelsHeight(3), BLACK);
    DrawText("Z:", PercentToPixelsWidth(3), PercentToPixelsHeight(91), PercentToPixelsHeight(3), BLACK);

    // x, y and z for VDV
    DrawText("X:", PercentToPixelsWidth(52), PercentToPixelsHeight(61), PercentToPixelsHeight(3), BLACK);
    DrawText("Y:", PercentToPixelsWidth(52), PercentToPixelsHeight(76), PercentToPixelsHeight(3), BLACK);
    DrawText("Z:", PercentToPixelsWidth(52), PercentToPixelsHeight(91), PercentToPixelsHeight(3), BLACK);

    return;
}

double HighestNumberInArray(double *AccelerationArray, int NumberOfElementsInArray)
{
    double MaxAcceleration = AccelerationArray[0];

    for (int i = 1; i < NumberOfElementsInArray; i++)
    {
        if (fabs(AccelerationArray[i]) > MaxAcceleration)
        {
            MaxAcceleration = fabs(AccelerationArray[i]);
        }
    }

    return MaxAcceleration;
}

void DisplayVDVAndRMS(void)
{

    // Text for RMS
    DrawText(TextFormat("%.3lf", RMSX), PercentToPixelsWidth(5), PercentToPixelsHeight(61), PercentToPixelsHeight(3), BLACK);
    DrawText(TextFormat("%.3lf", RMSY), PercentToPixelsWidth(5), PercentToPixelsHeight(76), PercentToPixelsHeight(3), BLACK);
    DrawText(TextFormat("%.3lf", RMSZ), PercentToPixelsWidth(5), PercentToPixelsHeight(91), PercentToPixelsHeight(3), BLACK);

    // Text for VDV
    DrawText(TextFormat("%.3lf", VDVX), PercentToPixelsWidth(54), PercentToPixelsHeight(61), PercentToPixelsHeight(3), BLACK);
    DrawText(TextFormat("%.3lf", VDVY), PercentToPixelsWidth(54), PercentToPixelsHeight(76), PercentToPixelsHeight(3), BLACK);
    DrawText(TextFormat("%.3lf", VDVZ), PercentToPixelsWidth(54), PercentToPixelsHeight(91), PercentToPixelsHeight(3), BLACK);

    DrawCircle(PercentToPixelsWidth(48), PercentToPixelsHeight(62), DOT_RADIUS, IsValueExceeded(RMSX, ELV_RMS, EAV_RMS));
    DrawCircle(PercentToPixelsWidth(48), PercentToPixelsHeight(77), DOT_RADIUS, IsValueExceeded(RMSY, ELV_RMS, EAV_RMS));
    DrawCircle(PercentToPixelsWidth(48), PercentToPixelsHeight(92), DOT_RADIUS, IsValueExceeded(RMSZ, ELV_RMS, EAV_RMS));

    DrawCircle(PercentToPixelsWidth(97), PercentToPixelsHeight(62), DOT_RADIUS, IsValueExceeded(VDVX, ELV_VDV, EAV_VDV));
    DrawCircle(PercentToPixelsWidth(97), PercentToPixelsHeight(77), DOT_RADIUS, IsValueExceeded(VDVY, ELV_VDV, EAV_VDV));
    DrawCircle(PercentToPixelsWidth(97), PercentToPixelsHeight(92), DOT_RADIUS, IsValueExceeded(VDVZ, ELV_VDV, EAV_VDV));
}

Color IsValueExceeded(double Value, double ELV, double EAV)
{
    if (Value > ELV)
    {
        return RED;
    }

    if (Value > EAV)
    {
        return YELLOW;
    }

    return GREEN;
}