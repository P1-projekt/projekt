#include "raylib.h"
#include <stdio.h>
#include <math.h>

#define ROUNDNESS_EDGE 0.05f
#define LINES_EDGE 50
#define OUT_OF_RANGE(number) (number <= 0 || number > 100)
#define DATA_PER_SECOND 1000.0
#define DASH_SIZE 4
#define DASH_LENGTH 2


#define MONITOR_USED_PERCENTAGE 0.75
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
double LowestNumberInArray(double *AccelerationArray, int NumberOfElementsInArray);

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
    Vector2 LeftGraphStart = {PercentToPixelsWidth(4), PercentToPixelsHeight(44)};
    Vector2 UpwardEnd = {PercentToPixelsWidth(4), PercentToPixelsHeight(11)};
    Vector2 RightGraphEnd = {PercentToPixelsWidth(96), PercentToPixelsHeight(44)};
    Vector2 CenterLeft = {PercentToPixelsWidth(4), PercentToPixelsHeight(27)};
    Vector2 CenterRight = {PercentToPixelsWidth(96), PercentToPixelsHeight(27)};
    DrawLineEx(LeftGraphStart, UpwardEnd, 2.0f, BLACK);
    DrawLineEx(LeftGraphStart, RightGraphEnd, 2.0f, BLACK);
    DrawLineDashed(CenterLeft, CenterRight, DASH_SIZE, DASH_LENGTH, BLACK);

    // Dummy arrays
    double AccelerationX[11] = {12.0, 1.0, 15.0, 6.5, -3.2, 1.2, 8.4, 2.17, 19, 10, -19};
    double AccelerationY[10] = {10.2, 5, 9, 3, 2, 1, 10, 15, 12, 13};
    double AccelerationZ[10] = {12.0, 1.0, 15.0, 6.5, 3.2, 1.2, 8.4, 2.17, 19, 10};

    // Finds the number of element in the acceleration arrays
    int NumberOfElementsInArray = sizeof(AccelerationX) / sizeof(double);

    // Initializes a array to store the values in x (or t) axes, ex. 0.001, 0.002 .. etc.
    double T_Axes[NumberOfElementsInArray];

    // The last time unit, equals to the last element in the array
    double MaxTime = (NumberOfElementsInArray - 1) / DATA_PER_SECOND;

    // The highest acceleration unit.
    double MaxAccelerationX =
        HighestNumberInArray(AccelerationX, NumberOfElementsInArray);
    double MaxAccelerationY =
        HighestNumberInArray(AccelerationY, NumberOfElementsInArray);

    double MaxAccelerationZ =
        HighestNumberInArray(AccelerationZ, NumberOfElementsInArray);

    
    double MinAcceleration = LowestNumberInArray(AccelerationX, NumberOfElementsInArray);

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



    DrawLineStrip(DataPointX, NumberOfElementsInArray, RED);
    DrawLineStrip(DataPointY, NumberOfElementsInArray, GREEN);
    DrawLineStrip(DataPointZ, NumberOfElementsInArray, PURPLE);
    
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

double LowestNumberInArray(double *AccelerationArray, int NumberOfElementsInArray)
{
    double MinAcceleration = AccelerationArray[0];

    for (int i = 1; i < NumberOfElementsInArray; i++)
    {
        if (AccelerationArray[i] < MinAcceleration)
        {
            MinAcceleration = AccelerationArray[i];
        }
    }

    return MinAcceleration;
}
