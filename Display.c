#include "raylib.h"
#include <stdio.h>

#define DEF_PROGRAM_WIDTH 2000
#define DEF_PROGRAM_HEIGHT 750

<<<<<<< HEAD
void CheckMonitorCompatibility(int *pixelsX, int *pixelsY);
=======
void importCSV(char* fpath);
void CheckMonitorCompatibility(void);
void draw(void);
void setup(void);



float delta_time;
>>>>>>> 94762e8fb8eb76c9e2a2647e666a662d2c4b8204

int main(void)
{
    int *pixelsX;
    int *pixelsY;
    CheckMonitorCompatibility(pixelsX, pixelsY);

    InitWindow(*pixelsX, *pixelsY, "Resultater");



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

void CheckMonitorCompatibility(int *pixelsX, int *pixelsY)
{
    //Loads monitor width and height
    int usr_monitor = GetCurrentMonitor();

    int usr_monitorH = GetMonitorHeight(usr_monitor);
    int usr_monitorW = GetMonitorWidth(usr_monitor);

<<<<<<< HEAD
    if (usr_monitorW == 0 || usr_monitorH == 0){
        perror("Fejl i registrering af monitor");
=======
    // Maybe this should be changed to closing the program instead, 
    // but for now the program resizes the GUI
    if (usr_monitorW < DEF_PROGRAM_WIDTH || usr_monitorH < DEF_PROGRAM_HEIGHT)
    {
        int programW = usr_monitorW / 2;
        int programH = usr_monitorH / 2;

	
        SetWindowSize(programW, programH);
        SetWindowPosition(programW / 2, programH / 2);
>>>>>>> 94762e8fb8eb76c9e2a2647e666a662d2c4b8204
    }

    *pixelsX = usr_monitorW / 2;
    *pixelsY = usr_monitorH / 2;

    return;
}


void setup(void) {

  delta_time = GetFrameTime();


  
}
