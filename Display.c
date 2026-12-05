#include "raylib.h"
#include <stdio.h>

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

    if (MonitorSize.Width == 0 || MonitorSize.Height == 0)
    {
        perror("Fejl i registrering af monitor");
        CloseWindow();
        return;
    }

    // Resizes the program to 75% monitor height and width
    ProgramSize->Width = MonitorSize.Width * 0.75;
    ProgramSize->Height = MonitorSize.Height * 0.75;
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
    DrawRectangleRounded(Graph, 0.05f, 100, LIGHTGRAY);

    // Box for RMS
    DrawRectangleRounded(RMS, 0.05f, 100, LIGHTGRAY);

    // Box for VDV
    DrawRectangleRounded(VDV, 0.05f, 100, LIGHTGRAY);
    return;
}

void DrawGraph(void)
{
    int ticker;

    // Graph x and y lines
    Vector2 TStart = {PercentToPixelsWidth(4), PercentToPixelsHeight(44)};
    Vector2 TA_End = {PercentToPixelsWidth(4), PercentToPixelsHeight(11)};
    Vector2 AEnd = {PercentToPixelsWidth(96), PercentToPixelsHeight(44)};
    DrawLineEx(TStart, TA_End, 2.0f, BLACK);
    DrawLineEx(TStart, AEnd, 2.0f, BLACK);

    for (int i = 1; i <= 10; i++)
    {
        ticker += 100 * i / 10;

        Vector2 TickerLine = {ticker, PercentToPixelsHeight(45)};
    }

    return;
}

int PercentToPixelsHeight(int Percent)
{
    if (Percent <= 0 || Percent > 100)
    {
        perror("Procent er ikke i range 1 .. 100");
        return 0;
    }

    return (GetScreenHeight() * Percent) / 100;
}

int PercentToPixelsWidth(int Percent)
{
    if (Percent <= 0 || Percent > 100)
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
