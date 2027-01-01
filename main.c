#include "include/raylib.h"

#define RAYTMX_IMPLEMENTATION
#include "include/raytmx.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

typedef struct{
    Rectangle rec;
    Vector2 speed;
    Texture2D texture;
}Player;

TmxMap *level;
TmxMap *world;
TmxObject house;

Camera2D camera;
Player player;

void UpdateGame(void);
void UpdatePlayer(void);

int main(void){
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Rougelike"); 
    InitAudioDevice();
    SetTargetFPS(60);

    world = LoadTMX("data/overworld.tmx");
    level = LoadTMX("data/map.tmx");

    Vector2 worldCenter = {.x = (float)((world->tileWidth*world->width) / 2.0f), .y = (float)((world->tileHeight*world->height)/ 2.0f)};
    
    player = (Player){
        .rec = (Rectangle){.x = 100, 200, 8, 8},
        .speed = (Vector2){.x = 0, .y = 0},
        .texture = LoadTexture("Tiles/Colored/tile_0004.png"),
    };

    camera.rotation = 0.0;
    camera.zoom = 2.0;
    camera.target = worldCenter;
    camera.offset = (Vector2){SCREEN_WIDTH / 2.0, SCREEN_HEIGHT / 2.0};

    while (!WindowShouldClose()) {
        //update
        UpdateGame();
        //draw
        BeginDrawing();

        ClearBackground(RAYWHITE);
        BeginMode2D(camera);
        {
            DrawTMX(world, &camera, NULL, 0, 0, WHITE);
            DrawTexture(player.texture, player.rec.x, player.rec.y, WHITE);

        }
        EndMode2D();


        EndDrawing();
    }

    UnloadTexture(player.texture);
    
    CloseAudioDevice();
    CloseWindow();
}

void UpdateGame(void){
    UpdatePlayer();
    camera.target = (Vector2){player.rec.x, player.rec.y};
}

void UpdatePlayer(void){
    if (IsKeyDown(KEY_W)) {
        player.speed.y -= 5;
    }
    if (IsKeyDown(KEY_S)) {
        player.speed.y += 5;
    }
    if (IsKeyDown(KEY_A)) {
        player.speed.x -= 5;
    }
    if (IsKeyDown(KEY_D)) {
        player.speed.x += 5;
    }

    player.rec.x += player.speed.x;
    player.rec.y += player.speed.y;

    if (!IsKeyDown(KEY_D) || !IsKeyDown(KEY_A)) {
        player.speed.x *= 0.0;
    }
    if (!IsKeyDown(KEY_W) || !IsKeyDown(KEY_S)) {
        player.speed.y *= 0.0;
    }
}
