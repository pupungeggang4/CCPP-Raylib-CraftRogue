#include "gamevar.h"

#include "asset.h"
#include "save.h"
#include "scene.h"
#include "game.h"

void gameInit(GameVar* gameVar) {
    float aspRatio = 0.75;
    SetConfigFlags(FLAG_VSYNC_HINT);
    int width = 800, height = 600;
    InitWindow(width, height, "Planterguy's Advneture");
    #ifndef __APPLE__
    int mWidth = GetMonitorWidth(0); int mHeight = GetMonitorHeight(0);
    if (mWidth * aspRatio > height) {
        height = (int)(mHeight * 0.8); width = (int)(height / aspRatio);
    } else {
        width = (int)(mWidth * 0.8); height = (int)(width * aspRatio);
    }
    SetWindowSize(width, height);
    SetWindowPosition((mWidth - width) / 2, (mHeight - height) / 2);
    #endif
    SetExitKey(KEY_NULL);

    Camera2D tempCamera = {0}; gameVar->camera = tempCamera;
    gameVar->running = 1;

    assetLoad(&asset);
    saveRead(gameVar);
    sceneTitleReady(gameVar);
}

void gameLoop(GameVar* gameVar) {
    gameVar->dt = GetFrameTime();
    gameVar->camera.zoom = GetRenderWidth() / 800.0f;

    gameInputHandle(gameVar);
    sceneUpdates[gameVar->scene](gameVar);

    BeginDrawing();
    BeginMode2D(gameVar->camera);
    ClearBackground(RAYWHITE); 
    sceneRenders[gameVar->scene](gameVar);
    EndMode2D();
    EndDrawing();

    if (gameVar->sceneNext != -1) {
        gameVar->scene = gameVar->sceneNext;
        sceneReadys[gameVar->scene](gameVar);
        gameVar->sceneNext = -1;
    }

    if (WindowShouldClose()) gameVar->running = FALSE;
}

void gameInputHandle(GameVar* gameVar) {
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        Vector2 pos = GetMousePosition();
        pos = Vector2Scale(pos, 1 / gameVar->camera.zoom);
        printf("(%.0f, %.0f)\n", pos.x, pos.y);
        sceneMouseHandles[gameVar->scene](gameVar, pos, LEFT);

    } else if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
        Vector2 pos = GetMousePosition();
        pos = Vector2Scale(pos, 1 / gameVar->camera.zoom);
        printf("(%.0f, %.0f)\n", pos.x, pos.y);
        sceneMouseHandles[gameVar->scene](gameVar, pos, RIGHT);
    }
    sceneKeyHandles[gameVar->scene](gameVar);
}

void gameEnd(GameVar* gameVar) {
    assetDispose(&asset);
    CloseWindow();
}
