#include "include/raylib.h"

#define RAYTMX_IMPLEMENTATION
#include "include/raytmx.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

TmxMap *level;
TmxMap *world;

int main(void){
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Rougelike"); 
    InitAudioDevice();

    world = LoadTMX("data/overworld.tmx");
    level = LoadTMX("data/map.tmx");

    while (!WindowShouldClose()) {
        //update
    
        //draw
        BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawTMX(world, NULL, NULL, 0, 0, WHITE);

        EndDrawing();
    }
    
    CloseAudioDevice();
    CloseWindow();
}
