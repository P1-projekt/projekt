#include "raylib.h"
#include <stdio.h>

int main(void)
{
    InitWindow(1500, 800, "Resultater");

    //Indlæser user skærmbredde og skærmhøjde
    int usr_monitor = GetCurrentMonitor();
    int usr_monitorH = GetMonitorHeight(usr_monitor);
    int usr_monitorW = GetMonitorWidth(usr_monitor);

    

    printf(" Screen: %d Screen width: %d Screen height: %d", usr_monitor, usr_monitorW, usr_monitorH);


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