#include "scene.h"

#include "asset.h"
#include "ui.h"

#include "render.h"
#include "gamevar.h"

void sceneMenuReady(GameVar* gameVar) {
    gameVar->selectedMenu = 0;
}

void sceneMenuUpdate(GameVar* gameVar) {

}

void sceneMenuRender(GameVar* gameVar) {
    drawRect(uiMenu.rect, YELLOW);
    if (gameVar->selectedMenu == 0) {
        drawRect(uiMenu.buttonResume, PINK);
    } else if (gameVar->selectedMenu == 1) {
        drawRect(uiMenu.buttonGiveUp, PINK);
    } else if (gameVar->selectedMenu == 2) {
        drawRect(uiMenu.buttonSave, PINK);
    } else if (gameVar->selectedMenu == 3) {
        drawRect(uiMenu.buttonQuit, PINK);
    }
    drawText("Paused", uiMenu.textPaused, 20, BLACK);
    drawText("Resume", uiMenu.textResume, 20, BLACK);
    drawText("Give Up", uiMenu.textGiveUp, 20, BLACK);
    drawText("Save and Exit", uiMenu.textSave, 20, BLACK);
    drawText("Quit Game", uiMenu.textQuit, 20, BLACK);
}

void sceneMenuKeyHandle(GameVar* gameVar) {
    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) gameVar->selectedMenu = (gameVar->selectedMenu + 3) % 4;
    else if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) gameVar->selectedMenu = (gameVar->selectedMenu + 1) % 4;
    else if (IsKeyPressed(KEY_ENTER)) {
        if (gameVar->selectedMenu == 0) gameVar->menu = 0;
        else if (gameVar->selectedMenu == 1) {
            gameVar->sceneNext = S_TITLE;
        } else if (gameVar->selectedMenu == 2) {
            gameVar->sceneNext = S_TITLE;
        } else if (gameVar->selectedMenu == 3) gameVar->running = 0;
    }
}

void sceneMenuMouseHandle(GameVar* gameVar, Vector2 pos, int button) {
    if (button == LEFT) {
        if (CheckCollisionPointRec(pos, uiMenu.buttonResume)) {
            gameVar->menu = 0;
        } else if (CheckCollisionPointRec(pos, uiMenu.buttonGiveUp)) {
            gameVar->sceneNext = S_TITLE;
        } else if (CheckCollisionPointRec(pos, uiMenu.buttonSave)) {
            gameVar->sceneNext = S_TITLE;
        } else if (CheckCollisionPointRec(pos, uiMenu.buttonQuit)) {
            gameVar->running = FALSE;
        }
    }
}
