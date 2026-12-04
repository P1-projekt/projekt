#include "raylib.h"
#include <stdio.h>

#define DEF_PROGRAM_WIDTH 2000
#define DEF_PROGRAM_HEIGHT 750

void CheckMonitorCompatibility(int *pixelsX, int *pixelsY);

int main(void)
{
    int *pixelsX;
    int *pixelsY;
    CheckMonitorCompatibility(pixelsX, pixelsY);

    InitWindow(*pixelsX, *pixelsY, "Resultater");



    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(LIGHTGRAY);
            DrawText("Oversigt:", 20, 15, 30, BLACK);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}

void CheckMonitorCompatibility(int *pixelsX, int *pixelsY)
{
    //Loads monitor width and height
    int usr_monitor = GetCurrentMonitor();

    int usr_monitorH = GetMonitorHeight(usr_monitor);
    int usr_monitorW = GetMonitorWidth(usr_monitor);

    if (usr_monitorW == 0 || usr_monitorH == 0){
        perror("Fejl i registrering af monitor");
    }

    *pixelsX = usr_monitorW / 2;
    *pixelsY = usr_monitorH / 2;

    return;
}