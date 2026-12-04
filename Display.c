#include "raylib.h"
#include <stdio.h>

#define DEF_PROGRAM_WIDTH 1500
#define DEF_PROGRAM_HEIGHT 750

void importCSV(char* fpath);
void CheckMonitorCompatibility(void);
void draw(void);
void setup(void);



float delta_time;

int main(void)
{
    InitWindow(DEF_PROGRAM_WIDTH, DEF_PROGRAM_HEIGHT, "Resultater");
    CheckMonitorCompatibility();


    setup();

    
    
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

void CheckMonitorCompatibility(void)
{
    //Loads monitor width and height
    int usr_monitor = GetCurrentMonitor();
    int usr_monitorH = GetMonitorHeight(usr_monitor);
    int usr_monitorW = GetMonitorWidth(usr_monitor);

    // Maybe this should be changed to closing the program instead, 
    // but for now the program resizes the GUI
    if (usr_monitorW < DEF_PROGRAM_WIDTH || usr_monitorH < DEF_PROGRAM_HEIGHT)
    {
        int programW = usr_monitorW / 2;
        int programH = usr_monitorH / 2;

	
        SetWindowSize(programW, programH);
        SetWindowPosition(programW / 2, programH / 2);
    }

    return;
}


void setup(void) {

  delta_time = GetFrameTime();


  
}
