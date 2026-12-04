#include "raylib.h"
#include <stdio.h>

//Struct used to define sizes in pixels
struct PixelSize
{
    int Width;
    int Height;
};

//Struct used to define positions in pixels
struct PixelPosition
{
    int x;
    int y;
};

typedef struct PixelSize PixelSize;
typedef struct PixelPosition PixelPosition;

void ProgramSetup(PixelSize *ProgramSize);
void DrawShapes(PixelSize ProgramSize);
void DrawBackgroundShapes(PixelSize ProgramSize);
int PercentToPixelsHeight(int Percent);
int PercentToPixelsWidth(int Percent);

int main(void)
{
    //Struct to define the size of program   
    PixelSize ProgramSize;
    ProgramSetup(&ProgramSize);

    DrawShapes(ProgramSize);

    CloseWindow();
    return 0;
}

void ProgramSetup(PixelSize *ProgramSize)
{
    PixelSize MonitorSize;
    PixelPosition CenterProgramPosition;

    //Initializes a window
    InitWindow(1, 1, "Resultater");
    int usr_monitor = GetCurrentMonitor();

    MonitorSize.Height = GetMonitorHeight(usr_monitor);
    MonitorSize.Width = GetMonitorWidth(usr_monitor);
    
    if (MonitorSize.Width == 0 || MonitorSize.Height == 0){
        perror("Fejl i registrering af monitor");
        CloseWindow();
        return;
    }

    //Resizes the program to half monitor height and width
    ProgramSize->Width = MonitorSize.Width * 0.75;
    ProgramSize->Height = MonitorSize.Height * 0.75;
    SetWindowSize(ProgramSize->Width, ProgramSize->Height);

    //Centers program position
    CenterProgramPosition.x = (MonitorSize.Width - ProgramSize->Width) / 2;
    CenterProgramPosition.y = (MonitorSize.Height - ProgramSize->Height) / 2;
    SetWindowPosition(CenterProgramPosition.x, CenterProgramPosition.y);

    return;
}

void DrawShapes(PixelSize ProgramSize){
    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(LIGHTGRAY);

            //Titles on dashboard
            DrawText("Vibrationsanalyse", PercentToPixelsWidth(2), PercentToPixelsHeight(2), 35, BLACK);
            DrawText("Dashboard for analyse af RMS & VDV", PercentToPixelsWidth(2), PercentToPixelsHeight(6), 22, BLACK);

            
            DrawBackgroundShapes(ProgramSize);

            //Makes grid (only for temporary use)
            DrawLine(0, ProgramSize.Height * 0.75, ProgramSize.Width, ProgramSize.Height * 0.75, BLACK);
            DrawLine(0, ProgramSize.Height * 0.50, ProgramSize.Width, ProgramSize.Height * 0.50, BLACK);
            DrawLine(0, ProgramSize.Height * 0.25, ProgramSize.Width, ProgramSize.Height * 0.25, BLACK);

            DrawLine(ProgramSize.Width * 0.25, 0, ProgramSize.Width * 0.25, ProgramSize.Height, BLACK);
            DrawLine(ProgramSize.Width * 0.50, 0, ProgramSize.Width * 0.50, ProgramSize.Height, BLACK);
            DrawLine(ProgramSize.Width * 0.75, 0, ProgramSize.Width * 0.75, ProgramSize.Height, BLACK);
            
        EndDrawing();
    }
}

void DrawBackgroundShapes(PixelSize ProgramSize){

    //Graph for raw input
    DrawRectangle(PercentToPixelsWidth(2), PercentToPixelsHeight(6) + 24, PercentToPixelsWidth(96), PercentToPixelsHeight(50) - (24 + PercentToPixelsHeight(6)),BLACK);
    return;
}

int PercentToPixelsHeight(int Percent){
    if (Percent <= 0 || Percent > 100){
        perror("Procent er ikke i range 1 .. 100");
        return 0;
    }

    return (GetScreenHeight() * Percent) / 100;
}

int PercentToPixelsWidth(int Percent){
    if (Percent <= 0 || Percent > 100){
        perror("Procent er ikke i range 1 .. 100");
        return 0;
    }

    return (GetScreenWidth() * Percent) / 100;
}
