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

    // Dummy arrays
    // double AccelerationX[11] = {12.0, 1.0, 15.0, 6.5, -3.2, 1.2, 8.4, 2.17, 19, 10, -19};
    // double AccelerationY[10] = {10.2, 5, 9, 3, 2, 1, 10, 15, 12, 13};
    // double AccelerationZ[10] = {12.0, 1.0, 15.0, 6.5, 3.2, 1.2, 8.4, 2.17, 19, 10};

    double AccelerationX[300] = {
        0.12,
        0.24,
        0.38,
        0.51,
        0.63,
        0.42,
        0.18,
        -0.15,
        -0.32,
        -0.48,

        -0.65,
        -0.42,
        -0.21,
        0.11,
        0.34,
        0.56,
        0.72,
        0.43,
        0.25,
        -0.12,

        -0.34,
        -0.56,
        -0.82,
        -0.61,
        -0.28,
        0.16,
        0.48,
        0.82,
        1.15,
        1.42,

        1.86,
        2.45,
        3.12,
        4.85,
        6.42,
        8.73,
        12.45,
        15.82,
        18.64,
        14.32,

        9.84,
        4.62,
        -1.35,
        -6.48,
        -12.64,
        -15.82,
        -11.42,
        -7.86,
        -3.64,
        -0.42,

        2.46,
        4.82,
        3.65,
        1.82,
        -0.64,
        -2.42,
        -3.16,
        -1.84,
        -0.62,
        0.32,

        1.24,
        1.62,
        0.82,
        0.24,
        -0.32,
        -0.84,
        -1.12,
        -0.64,
        -0.21,
        0.18,

        0.42,
        0.68,
        0.52,
        0.31,
        -0.12,
        -0.38,
        -0.52,
        -0.46,
        -0.24,
        0.16,

        0.38,
        0.65,
        0.94,
        1.32,
        1.84,
        2.42,
        3.85,
        5.62,
        7.84,
        9.42,

        11.64,
        13.82,
        10.46,
        6.82,
        2.42,
        -2.84,
        -6.42,
        -9.84,
        -11.62,
        -8.42,

        -5.62,
        -2.82,
        0.42,
        2.84,
        4.32,
        3.64,
        1.82,
        -0.62,
        -2.42,
        -3.12,

        -2.24,
        -0.84,
        0.32,
        1.24,
        1.84,
        1.42,
        0.64,
        -0.18,
        -0.82,
        -1.24,

        -0.84,
        -0.42,
        0.16,
        0.38,
        0.62,
        0.84,
        0.46,
        0.12,
        -0.24,
        -0.58,

        -0.84,
        -0.42,
        -0.16,
        0.24,
        0.42,
        0.68,
        0.82,
        0.54,
        0.28,
        -0.12,

        -0.32,
        -0.64,
        -0.82,
        -0.48,
        -0.16,
        0.38,
        0.84,
        1.42,
        2.84,
        4.62,

        7.84,
        11.42,
        16.84,
        21.62,
        25.84,
        19.42,
        12.84,
        5.42,
        -3.84,
        -12.62,

        -19.84,
        -23.42,
        -18.64,
        -12.42,
        -6.82,
        -1.24,
        3.82,
        6.42,
        8.24,
        5.82,

        2.84,
        -0.64,
        -3.82,
        -5.42,
        -4.62,
        -2.84,
        -0.62,
        1.42,
        2.84,
        3.42,

        2.42,
        1.24,
        -0.42,
        -1.64,
        -2.42,
        -1.82,
        -0.84,
        0.42,
        1.24,
        1.62,

        0.84,
        0.42,
        -0.32,
        -0.82,
        -1.24,
        -0.84,
        -0.42,
        0.12,
        0.46,
        0.82,

        0.64,
        0.32,
        -0.12,
        -0.42,
        -0.62,
        -0.82,
        -0.42,
        -0.16,
        0.24,
        0.52,

        0.84,
        1.24,
        1.82,
        2.42,
        3.24,
        4.62,
        6.82,
        8.42,
        10.62,
        12.84,

        15.42,
        11.84,
        7.42,
        2.82,
        -2.42,
        -6.84,
        -10.42,
        -13.84,
        -10.82,
        -7.42,

        -3.84,
        -0.42,
        2.42,
        4.82,
        5.42,
        3.84,
        1.82,
        -0.42,
        -2.84,
        -3.42,

        -2.84,
        -1.42,
        0.24,
        1.42,
        2.42,
        1.84,
        0.82,
        -0.24,
        -1.24,
        -1.82,

        -1.24,
        -0.64,
        0.12,
        0.64,
        0.84,
        1.24,
        0.82,
        0.42,
        -0.16,
        -0.62,

        -0.84,
        -0.62,
        -0.32,
        0.12,
        0.42,
        0.62,
        0.84,
        0.52,
        0.24,
        -0.12,

        -0.42,
        -0.64,
        -0.82,
        -0.52,
        -0.24,
        0.16,
        0.42,
        0.64,
        0.52,
        0.32,

        0.12,
        -0.24,
        -0.42,
        -0.64,
        -0.42,
        -0.22,
        0.12,
        0.32,
        0.52,
        0.42,

        0.24,
        0.12,
        -0.16,
        -0.32,
        -0.42,
        -0.24,
        -0.12,
        0.16,
        0.24,
        0.12};
    double AccelerationY[300] = {
        0.08,
        0.17,
        0.26,
        0.35,
        0.42,
        0.28,
        0.12,
        -0.08,
        -0.21,
        -0.34,

        -0.42,
        -0.31,
        -0.14,
        0.08,
        0.22,
        0.38,
        0.48,
        0.32,
        0.16,
        -0.08,

        -0.22,
        -0.38,
        -0.54,
        -0.42,
        -0.18,
        0.12,
        0.32,
        0.56,
        0.78,
        0.96,

        1.24,
        1.82,
        2.46,
        3.24,
        4.82,
        6.42,
        8.64,
        10.82,
        12.46,
        10.24,

        7.42,
        3.24,
        -0.82,
        -4.62,
        -8.24,
        -10.42,
        -8.64,
        -5.42,
        -2.46,
        -0.24,

        1.62,
        3.24,
        2.46,
        1.24,
        -0.42,
        -1.62,
        -2.24,
        -1.24,
        -0.42,
        0.22,

        0.84,
        1.12,
        0.62,
        0.18,
        -0.24,
        -0.62,
        -0.82,
        -0.42,
        -0.16,
        0.12,

        0.32,
        0.48,
        0.38,
        0.22,
        -0.08,
        -0.24,
        -0.38,
        -0.32,
        -0.16,
        0.12,

        0.28,
        0.46,
        0.68,
        0.94,
        1.32,
        1.82,
        2.64,
        3.82,
        5.42,
        6.84,

        8.24,
        9.82,
        7.42,
        4.82,
        1.64,
        -1.82,
        -4.42,
        -6.82,
        -8.24,
        -5.82,

        -3.84,
        -1.82,
        0.32,
        1.82,
        2.84,
        2.42,
        1.24,
        -0.42,
        -1.62,
        -2.24,

        -1.62,
        -0.62,
        0.24,
        0.82,
        1.24,
        0.94,
        0.42,
        -0.12,
        -0.62,
        -0.84,

        -0.62,
        -0.32,
        0.12,
        0.28,
        0.42,
        0.62,
        0.32,
        0.08,
        -0.18,
        -0.42,

        -0.62,
        -0.32,
        -0.12,
        0.18,
        0.32,
        0.48,
        0.62,
        0.38,
        0.18,
        -0.08,

        -0.24,
        -0.42,
        -0.62,
        -0.32,
        -0.12,
        0.28,
        0.62,
        1.24,
        2.42,
        3.84,

        5.42,
        8.24,
        11.82,
        14.62,
        17.84,
        13.42,
        8.84,
        3.82,
        -2.64,
        -8.42,

        -13.84,
        -16.42,
        -12.84,
        -8.42,
        -4.82,
        -0.84,
        2.42,
        4.42,
        5.82,
        4.24,

        1.82,
        -0.42,
        -2.62,
        -3.82,
        -3.24,
        -1.82,
        -0.42,
        0.94,
        1.82,
        2.42,

        1.62,
        0.84,
        -0.32,
        -1.24,
        -1.82,
        -1.24,
        -0.62,
        0.32,
        0.84,
        1.12,

        0.62,
        0.32,
        -0.24,
        -0.62,
        -0.84,
        -0.62,
        -0.32,
        0.08,
        0.32,
        0.62,

        0.42,
        0.22,
        -0.08,
        -0.32,
        -0.42,
        -0.62,
        -0.32,
        -0.12,
        0.18,
        0.38,

        0.62,
        0.84,
        1.24,
        1.82,
        2.42,
        3.24,
        4.82,
        5.82,
        7.42,
        8.84,

        10.82,
        8.24,
        5.42,
        1.82,
        -1.62,
        -4.82,
        -7.42,
        -9.84,
        -7.42,
        -5.24,

        -2.64,
        -0.32,
        1.82,
        3.24,
        3.82,
        2.64,
        1.24,
        -0.32,
        -1.82,
        -2.42,

        -1.82,
        -0.94,
        0.18,
        0.94,
        1.62,
        1.24,
        0.62,
        -0.18,
        -0.84,
        -1.24,

        -0.84,
        -0.42,
        0.08,
        0.42,
        0.62,
        0.84,
        0.62,
        0.32,
        -0.12,
        -0.42,

        -0.62,
        -0.42,
        -0.24,
        0.08,
        0.32,
        0.42,
        0.62,
        0.38,
        0.18,
        -0.08,

        -0.32,
        -0.42,
        -0.62,
        -0.38,
        -0.18,
        0.12,
        0.32,
        0.42,
        0.38,
        0.22,

        0.08,
        -0.18,
        -0.32,
        -0.42,
        -0.32,
        -0.16,
        0.08,
        0.22,
        0.38,
        0.32,

        0.18,
        0.08,
        -0.12,
        -0.22,
        -0.32,
        -0.18,
        -0.08,
        0.12,
        0.18,
        0.08};
    double AccelerationZ[300] = {
        0.18,
        0.32,
        0.54,
        0.72,
        0.86,
        0.58,
        0.24,
        -0.22,
        -0.46,
        -0.68,

        -0.92,
        -0.62,
        -0.32,
        0.16,
        0.48,
        0.78,
        0.98,
        0.62,
        0.34,
        -0.18,

        -0.48,
        -0.78,
        -1.12,
        -0.84,
        -0.38,
        0.24,
        0.68,
        1.12,
        1.62,
        2.04,

        2.64,
        3.42,
        4.82,
        6.84,
        9.42,
        12.64,
        17.82,
        23.46,
        28.64,
        21.82,

        14.62,
        6.84,
        -2.42,
        -9.84,
        -18.64,
        -24.82,
        -17.42,
        -11.64,
        -5.42,
        -0.64,

        3.64,
        7.42,
        5.84,
        2.64,
        -1.12,
        -3.84,
        -4.82,
        -2.84,
        -0.94,
        0.48,

        1.84,
        2.42,
        1.24,
        0.38,
        -0.48,
        -1.24,
        -1.64,
        -0.94,
        -0.32,
        0.28,

        0.62,
        0.98,
        0.78,
        0.46,
        -0.18,
        -0.56,
        -0.78,
        -0.64,
        -0.38,
        0.24,

        0.56,
        0.94,
        1.42,
        1.84,
        2.64,
        3.42,
        5.82,
        8.64,
        11.82,
        14.64,

        17.82,
        20.84,
        16.42,
        10.64,
        3.84,
        -4.42,
        -9.84,
        -14.62,
        -18.42,
        -12.84,

        -8.42,
        -4.24,
        0.64,
        4.42,
        6.84,
        5.42,
        2.64,
        -0.94,
        -3.64,
        -4.82,

        -3.42,
        -1.24,
        0.48,
        1.84,
        2.64,
        2.12,
        0.94,
        -0.28,
        -1.24,
        -1.84,

        -1.24,
        -0.64,
        0.24,
        0.56,
        0.94,
        1.24,
        0.68,
        0.18,
        -0.38,
        -0.84,

        -1.24,
        -0.62,
        -0.24,
        0.38,
        0.64,
        0.98,
        1.24,
        0.82,
        0.42,
        -0.18,

        -0.48,
        -0.94,
        -1.24,
        -0.72,
        -0.24,
        0.56,
        1.24,
        2.42,
        4.62,
        7.24,

        11.82,
        17.64,
        24.82,
        32.46,
        38.64,
        29.82,
        19.42,
        8.64,
        -5.82,
        -18.42,

        -29.64,
        -34.82,
        -27.42,
        -18.64,
        -10.42,
        -1.84,
        5.82,
        9.64,
        12.42,
        8.84,

        4.42,
        -0.94,
        -5.82,
        -8.42,
        -7.24,
        -4.42,
        -0.94,
        2.24,
        4.42,
        5.24,

        3.64,
        1.84,
        -0.64,
        -2.42,
        -3.64,
        -2.84,
        -1.24,
        0.64,
        1.84,
        2.42,

        1.24,
        0.64,
        -0.48,
        -1.24,
        -1.84,
        -1.24,
        -0.64,
        0.18,
        0.68,
        1.24,

        0.94,
        0.48,
        -0.18,
        -0.64,
        -0.94,
        -1.24,
        -0.64,
        -0.24,
        0.38,
        0.78,

        1.24,
        1.84,
        2.64,
        3.64,
        4.82,
        7.24,
        10.42,
        12.84,
        16.42,
        19.64,

        23.82,
        18.42,
        11.64,
        4.42,
        -3.84,
        -10.42,
        -15.82,
        -21.64,
        -16.42,
        -11.64,

        -5.82,
        -0.64,
        3.84,
        7.42,
        8.64,
        5.82,
        2.64,
        -0.64,
        -4.42,
        -5.24,

        -4.42,
        -2.24,
        0.38,
        2.24,
        3.64,
        2.84,
        1.24,
        -0.38,
        -1.84,
        -2.84,

        -1.84,
        -0.94,
        0.18,
        0.94,
        1.24,
        1.84,
        1.24,
        0.64,
        -0.24,
        -0.94,

        -1.24,
        -0.94,
        -0.48,
        0.18,
        0.64,
        0.94,
        1.24,
        0.78,
        0.38,
        -0.18,

        -0.64,
        -0.94,
        -1.24,
        -0.78,
        -0.38,
        0.24,
        0.64,
        0.94,
        0.78,
        0.48,

        0.18,
        -0.38,
        -0.64,
        -0.94,
        -0.64,
        -0.32,
        0.18,
        0.48,
        0.78,
        0.64,

        0.38,
        0.18,
        -0.24,
        -0.48,
        -0.64,
        -0.38,
        -0.18,
        0.24,
        0.38,
        0.18};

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

    DrawText(TextFormat("Tid (s): %.3lf", MaxTime), PercentToPixelsWidth(90), PercentToPixelsHeight(46), PercentToPixelsHeight(2), BLACK);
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
