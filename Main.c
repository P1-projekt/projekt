#include "raylib.h"
#include <stdio.h>
#include <math.h>

// Excludes certain parts of "Windows.h" to avoid
// naming conflicts with raylib functions
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define NOUSER

// Source code Files
#include "Input_handler.h"
#include "Calculate.h"
#include "TestData.h"

// Functions
#define OUT_OF_RANGE(number) (number <= 0 || number > 100)

// Numbers
#define ROUNDNESS_EDGE 0.05f
#define LINE_THICKNESS 2.5f
#define GRAPH_THICKNESS 2.0f

#define DEFAULT_WINDOW_SIZE 1
#define DASH_LENGTH 2
#define DASH_SIZE 4
#define FPS_LIMIT 30
#define LINES_EDGE 50

#define EAV_RMS 0.5
#define MONITOR_USED_PERCENTAGE 0.75
#define ELV_RMS 1.15
#define EAV_VDV 9.1
#define ELV_VDV 21.0
#define DATA_PER_SECOND 500.0
#define ONE_TIME_UNIT 1 / DATA_PER_SECOND

#define DOT_RADIUS PercentToPixelsHeight(1)

// TEST_MODE = 1, program generate random sample data
// TEST_MODE = 0, program will read data from sensor
#define TEST_MODE 1
#define TEST_MODE_SAMPLE_SIZE 5000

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

typedef struct pixelSize pixelSize;
typedef struct pixelPosition pixelPosition;

// Declaration of variables for
// displaying VDV and RMS
double VDVX;
double VDVY;
double VDVZ;
double RMSX;
double RMSY;
double RMSZ;

// Program setup
void ProgramSetup(void);

// Graphics and visualization
void DrawDashboard(double X[], double Y[], double Z[], int SampleSize);
void DrawTextTitles(void);
void DrawBackgroundShapes(void);
void DrawGraph(double X[], double Y[], double Z[], int SampleSize);
void DisplayVDVAndRMS(void);

// Conversions
int PercentToPixelsHeight(int Percent);
int PercentToPixelsWidth(int Percent);

// Data processing
double HighestNumberInArray(const double *AccelerationArray, int NumberOfElementsInArray);

// Evaluation of VDV and RMS
Color IsValueExceeded(const double Value, const double ELV, const double EAV);

int main(void)
{
    // Number of samples that the sensor will
    // registers per axis
    int SampleSize;

    if (TEST_MODE)
    {
        SampleSize = TEST_MODE_SAMPLE_SIZE;
        GenerateDummyData(X, Y, Z);
    }
    else
    {
        SampleSize = DataInput(X, Y, Z);
    }

    // Calculate RMS and VDV for each axis
    CalculateRMSAndVDV(MAX_INPUTS, DATA_PER_SECOND, X, Y, Z,
                       &RMSX, &RMSY, &RMSZ, &VDVX, &VDVY, &VDVZ);

    // Initializes the program and determines its window size
    ProgramSetup();

    // Displaying the program
    DrawDashboard(X, Y, Z, SampleSize);

    // Terminates the program
    CloseWindow();
    return 0;
}

void ProgramSetup(void)
{
    pixelSize ProgramSize;
    pixelSize MonitorSize;
    pixelPosition CenterProgramPosition;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    InitWindow(DEFAULT_WINDOW_SIZE, DEFAULT_WINDOW_SIZE, "Dashboard");

    // Fetches the users current monitor and the dimensions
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
    ProgramSize.Width = MonitorSize.Width * MONITOR_USED_PERCENTAGE;
    ProgramSize.Height = MonitorSize.Height * MONITOR_USED_PERCENTAGE;
    SetWindowSize(ProgramSize.Width, ProgramSize.Height);

    SetTargetFPS(FPS_LIMIT);

    // Centers program position
    CenterProgramPosition.x = (MonitorSize.Width - ProgramSize.Width) / 2;
    CenterProgramPosition.y = (MonitorSize.Height - ProgramSize.Height) / 2;
    SetWindowPosition(CenterProgramPosition.x, CenterProgramPosition.y);

    return;
}

void DrawDashboard(double X[], double Y[], double Z[], int SampleSize)
{
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        DrawBackgroundShapes();
        DrawGraph(X, Y, Z, SampleSize);
        DrawTextTitles();
        DisplayVDVAndRMS();

        EndDrawing();
    }
}

void DrawBackgroundShapes(void)
{
    // Areas
    Rectangle Graph = {PercentToPixelsWidth(2), PercentToPixelsHeight(9), PercentToPixelsWidth(96), PercentToPixelsHeight(40)};
    Rectangle RMS = {PercentToPixelsWidth(2), PercentToPixelsHeight(51), PercentToPixelsWidth(47), PercentToPixelsHeight(48)};
    Rectangle VDV = {PercentToPixelsWidth(51), PercentToPixelsHeight(51), PercentToPixelsWidth(47), PercentToPixelsHeight(48)};

    // Display the areas
    DrawRectangleRounded(Graph, ROUNDNESS_EDGE, LINES_EDGE, LIGHTGRAY);
    DrawRectangleRounded(RMS, ROUNDNESS_EDGE, LINES_EDGE, LIGHTGRAY);
    DrawRectangleRounded(VDV, ROUNDNESS_EDGE, LINES_EDGE, LIGHTGRAY);

    return;
}

void DrawGraph(double X[], double Y[], double Z[], int NumberOfElementsInArray)
{
    // Outer lines of graph
    Vector2 LeftGraphStart = {PercentToPixelsWidth(9), PercentToPixelsHeight(44)};
    Vector2 UpwardEnd = {PercentToPixelsWidth(9), PercentToPixelsHeight(11)};
    Vector2 RightGraphEnd = {PercentToPixelsWidth(96), PercentToPixelsHeight(44)};
    Vector2 CenterLeft = {PercentToPixelsWidth(9), PercentToPixelsHeight(27)};
    Vector2 CenterRight = {PercentToPixelsWidth(96), PercentToPixelsHeight(27)};

    DrawLineEx(LeftGraphStart, UpwardEnd, GRAPH_THICKNESS, BLACK);
    DrawLineEx(LeftGraphStart, RightGraphEnd, GRAPH_THICKNESS, BLACK);
    DrawLineDashed(CenterLeft, CenterRight, DASH_SIZE, DASH_LENGTH, BLACK);

    // Array to store the values in the time (T) axes in seconds
    double T_Axes[NumberOfElementsInArray];

    // Calculate the last sample time, as the first sample start at t = 0
    double LastSampleTime = (NumberOfElementsInArray - 1) / DATA_PER_SECOND;

    double MaxAccelerationX = HighestNumberInArray(X, NumberOfElementsInArray);
    double MaxAccelerationY = HighestNumberInArray(Y, NumberOfElementsInArray);
    double MaxAccelerationZ = HighestNumberInArray(Z, NumberOfElementsInArray);

    // Points to display on graph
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

        DataPointX[i].x = LeftGraphStart.x + (T_Axes[i] / LastSampleTime) * GraphWidth;
        DataPointY[i].x = LeftGraphStart.x + (T_Axes[i] / LastSampleTime) * GraphWidth;
        DataPointZ[i].x = LeftGraphStart.x + (T_Axes[i] / LastSampleTime) * GraphWidth;

        DataPointX[i].y = (LeftGraphStart.y - GraphHeight / 2) - (X[i] / MaxAccelerationX) * (GraphHeight / 2);
        DataPointY[i].y = (LeftGraphStart.y - GraphHeight / 2) - (Y[i] / MaxAccelerationY) * (GraphHeight / 2);
        DataPointZ[i].y = (LeftGraphStart.y - GraphHeight / 2) - (Z[i] / MaxAccelerationZ) * (GraphHeight / 2);
    }

    // Draws lines between each point
    for (int j = 0; j < NumberOfElementsInArray - 1; j++)
    {
        DrawLineEx(DataPointX[j], DataPointX[j + 1], LINE_THICKNESS, BLUE);
        DrawLineEx(DataPointY[j], DataPointY[j + 1], LINE_THICKNESS, ORANGE);
        DrawLineEx(DataPointZ[j], DataPointZ[j + 1], LINE_THICKNESS, BROWN);
    }

    // Axis descriptions. ONE_TIME_UNIT is added because T_Axes starts at 0
    DrawText(TextFormat("Tid (s): %.3lf", LastSampleTime + ONE_TIME_UNIT), PercentToPixelsWidth(90), PercentToPixelsHeight(46), PercentToPixelsHeight(2), BLACK);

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
    // Titles on dashboard top left corner
    DrawText("Vibrationsanalyse", PercentToPixelsWidth(2), PercentToPixelsHeight(2), PercentToPixelsHeight(3), BLACK);
    DrawText("Dashboard for analyse af RMS & VDV", PercentToPixelsWidth(2), PercentToPixelsHeight(6), PercentToPixelsHeight(2), BLACK);

    // Graph lines descriptions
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

// Used to define the max range in the graph area
double HighestNumberInArray(const double *AccelerationArray, int NumberOfElementsInArray)
{
    double MaxAcceleration = fabs(AccelerationArray[0]);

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

    // Text for displaying value of RMS
    DrawText(TextFormat("%.3lf", RMSX), PercentToPixelsWidth(5), PercentToPixelsHeight(61), PercentToPixelsHeight(3), BLACK);
    DrawText(TextFormat("%.3lf", RMSY), PercentToPixelsWidth(5), PercentToPixelsHeight(76), PercentToPixelsHeight(3), BLACK);
    DrawText(TextFormat("%.3lf", RMSZ), PercentToPixelsWidth(5), PercentToPixelsHeight(91), PercentToPixelsHeight(3), BLACK);

    // Text for displaying value of VDV
    DrawText(TextFormat("%.3lf", VDVX), PercentToPixelsWidth(54), PercentToPixelsHeight(61), PercentToPixelsHeight(3), BLACK);
    DrawText(TextFormat("%.3lf", VDVY), PercentToPixelsWidth(54), PercentToPixelsHeight(76), PercentToPixelsHeight(3), BLACK);
    DrawText(TextFormat("%.3lf", VDVZ), PercentToPixelsWidth(54), PercentToPixelsHeight(91), PercentToPixelsHeight(3), BLACK);

    // Status circle for checking if RMS limits are exceeded
    DrawCircle(PercentToPixelsWidth(48), PercentToPixelsHeight(62), DOT_RADIUS, IsValueExceeded(RMSX, ELV_RMS, EAV_RMS));
    DrawCircle(PercentToPixelsWidth(48), PercentToPixelsHeight(77), DOT_RADIUS, IsValueExceeded(RMSY, ELV_RMS, EAV_RMS));
    DrawCircle(PercentToPixelsWidth(48), PercentToPixelsHeight(92), DOT_RADIUS, IsValueExceeded(RMSZ, ELV_RMS, EAV_RMS));

    // Status circle for checking if RMS limits are exceeded
    DrawCircle(PercentToPixelsWidth(97), PercentToPixelsHeight(62), DOT_RADIUS, IsValueExceeded(VDVX, ELV_VDV, EAV_VDV));
    DrawCircle(PercentToPixelsWidth(97), PercentToPixelsHeight(77), DOT_RADIUS, IsValueExceeded(VDVY, ELV_VDV, EAV_VDV));
    DrawCircle(PercentToPixelsWidth(97), PercentToPixelsHeight(92), DOT_RADIUS, IsValueExceeded(VDVZ, ELV_VDV, EAV_VDV));
}

Color IsValueExceeded(const double Value, const double ELV, const double EAV)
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
