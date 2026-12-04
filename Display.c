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

void ProgramSetup(void);
void DrawShapes(void);

int main(void)
{   
    ProgramSetup();

    DrawShapes();

    CloseWindow();
    return 0;
}

void ProgramSetup(void)
{
    PixelSize MonitorSize;
    PixelSize ProgramSize;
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
    ProgramSize.Width = MonitorSize.Width / 2;
    ProgramSize.Height = MonitorSize.Height / 2;
    SetWindowSize(ProgramSize.Width, ProgramSize.Height);

    //Centers program position
    CenterProgramPosition.x = (MonitorSize.Width - ProgramSize.Width) / 2;
    CenterProgramPosition.y = (MonitorSize.Height - ProgramSize.Height) / 2;
    SetWindowPosition(CenterProgramPosition.x, CenterProgramPosition.y);

    return;
}

void DrawShapes(void){
    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(LIGHTGRAY);
            DrawText("Oversigt:", 20, 15, 30, BLACK);
        EndDrawing();
    }
}