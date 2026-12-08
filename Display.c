#include "raylib.h"
#include <stdio.h>
#include <math.h>

// Functions
#define OUT_OF_RANGE(number) (number <= 0 || number > 100)

// Numbers
#define ROUNDNESS_EDGE 0.05f
#define LINES_EDGE 50
#define DATA_PER_SECOND 1000.0
#define DASH_SIZE 4
#define DASH_LENGTH 2
#define MONITOR_USED_PERCENTAGE 0.75
#define LINE_THICKNESS 2.5f

// Struct used to define sizes in pixels
struct PixelSize
{
    int Width;
    int Height;
};

// Struct used to define positions in pixels
struct PixelPosition
{
    int x;
    int y;
};

typedef struct PixelSize PixelSize;
typedef struct PixelPosition PixelPosition;

// Prototypes
void ProgramSetup(PixelSize *ProgramSize);
void DrawShapes(void);
void DrawTextTitles(void);
void DrawBackgroundShapes(void);
void DrawGraph(void);
int PercentToPixelsHeight(int Percent);
int PercentToPixelsWidth(int Percent);
double HighestNumberInArray(double *AccelerationArray, int NumberOfElementsInArray);
void DisplayVDVAndRMS(void);

int main(void)
{
    // Struct to define the size of program
    PixelSize ProgramSize;
    ProgramSetup(&ProgramSize);

    DrawShapes();

    CloseWindow();
    return 0;
}

void ProgramSetup(PixelSize *ProgramSize)
{

    PixelSize MonitorSize;
    PixelPosition CenterProgramPosition;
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

    // Centers program position
    CenterProgramPosition.x = (MonitorSize.Width - ProgramSize->Width) / 2;
    CenterProgramPosition.y = (MonitorSize.Height - ProgramSize->Height) / 2;
    SetWindowPosition(CenterProgramPosition.x, CenterProgramPosition.y);

    return;
}

void DrawShapes(void)
{
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        DrawBackgroundShapes();
        DrawGraph();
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

void DrawGraph(void)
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
    double AccelerationX[30] = {
        0.12, 0.24, 0.38, -0.51, -0.63,
        0.42, 1.18, 3.15, 8.32, 15.48,
        21.65, 12.42, 4.21, -6.11, -16.34,
        -23.56, -9.72, -3.43, 0.25, 4.12,
        6.34, 2.56, -2.82, -4.61, -1.28,
        0.16, 0.48, 0.82, -0.15, 0.42};

    double AccelerationY[30] = {
        0.08, 0.17, -0.26, 0.35, 0.42,
        -0.28, 0.12, 1.08, 3.21, 6.34,
        12.42, 8.31, 2.14, -4.08, -8.22,
        -14.38, -6.48, -1.32, 2.16, 5.08,
        3.22, 1.38, -1.54, -2.42, -0.18,
        0.12, 0.32, -0.56, 0.78, 0.96};

    double AccelerationZ[30] = {
        0.18, 0.32, 0.54, -0.72, -0.86,
        0.58, 1.24, 4.22, 12.46, 23.68,
        32.92, 18.62, 6.32, -9.16, -24.48,
        -34.78, -16.98, -5.62, 3.34, 8.18,
        12.48, 4.78, -3.12, -6.84, -2.38,
        0.24, 0.68, 1.12, -0.62, 0.04};

    // Finds the number of element in the acceleration arrays
    int NumberOfElementsInArray = sizeof(AccelerationX) / sizeof(double);

    // Initializes a array to store the values in x (or t) axes, ex. 0.001, 0.002 .. etc.
    double T_Axes[NumberOfElementsInArray];

    // The last time unit, equals to the last element in the array
    double MaxTime = (NumberOfElementsInArray - 1) / DATA_PER_SECOND;

    // The highest acceleration unit.
    double MaxAccelerationX = HighestNumberInArray(AccelerationX, NumberOfElementsInArray);
    double MaxAccelerationY = HighestNumberInArray(AccelerationY, NumberOfElementsInArray);
    double MaxAccelerationZ = HighestNumberInArray(AccelerationZ, NumberOfElementsInArray);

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

        DataPointX[i].y = (LeftGraphStart.y - GraphHeight / 2) - (AccelerationX[i] / MaxAccelerationX) * (GraphHeight / 2);
        DataPointY[i].y = (LeftGraphStart.y - GraphHeight / 2) - (AccelerationY[i] / MaxAccelerationY) * (GraphHeight / 2);
        DataPointZ[i].y = (LeftGraphStart.y - GraphHeight / 2) - (AccelerationY[i] / MaxAccelerationZ) * (GraphHeight / 2);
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
    int Axis_X = 0;
    int Axis_Y = 1;
    int Axis_Z = 2;

    // Dummy resultater for vdv (x, y, z)
    double VDV[3] = {22.445, 1.354, 5.376};

    // Dummy resultater for RMS (x, y, z)
    double RMS[3] = {34.534, 1.454, 99.423};

    // Text for RMS
    DrawText(TextFormat("%.3lf", RMS[Axis_X]), PercentToPixelsWidth(5), PercentToPixelsHeight(61), PercentToPixelsHeight(3), BLACK);
    DrawText(TextFormat("%.3lf", RMS[Axis_Y]), PercentToPixelsWidth(5), PercentToPixelsHeight(76), PercentToPixelsHeight(3), BLACK);
    DrawText(TextFormat("%.3lf", RMS[Axis_Z]), PercentToPixelsWidth(5), PercentToPixelsHeight(91), PercentToPixelsHeight(3), BLACK);

    // Text for VDV
    DrawText(TextFormat("%.3lf", VDV[Axis_X]), PercentToPixelsWidth(54), PercentToPixelsHeight(61), PercentToPixelsHeight(3), BLACK);
    DrawText(TextFormat("%.3lf", VDV[Axis_Y]), PercentToPixelsWidth(54), PercentToPixelsHeight(76), PercentToPixelsHeight(3), BLACK);
    DrawText(TextFormat("%.3lf", VDV[Axis_Z]), PercentToPixelsWidth(54), PercentToPixelsHeight(91), PercentToPixelsHeight(3), BLACK);
}
