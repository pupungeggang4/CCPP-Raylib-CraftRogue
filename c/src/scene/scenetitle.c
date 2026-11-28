#include "scene.h"

#include "asset.h"
#include "ui.h"

#include "render.h"
#include "gamevar.h"

void sceneTitleReady(GameVar* gameVar) {
    gameVar->selectedTitle = 0;
}

void sceneTitleUpdate(GameVar* gameVar) {

}

void sceneTitleRender(GameVar* gameVar) {
    drawText("Planterguy Adventure", uiTitle.textTitle, 20, BLACK);
    drawRect(uiTitle.buttonAdventure, YELLOW);
    drawRect(uiTitle.buttonSurvival, YELLOW);
    drawRect(uiTitle.buttonLoad, GRAY);
    drawRect(uiTitle.buttonQuit, YELLOW);
    if (gameVar->selectedTitle == 0) {
        drawRect(uiTitle.buttonAdventure, PINK);
    } else if (gameVar->selectedTitle == 1) {
        drawRect(uiTitle.buttonSurvival, PINK);
    } else if (gameVar->selectedTitle == 2) {
        drawRect(uiTitle.buttonLoad, LIGHTGRAY);
    } else if (gameVar->selectedTitle == 3) {
        drawRect(uiTitle.buttonQuit, PINK);
    }
    drawText("Adventure Mode", uiTitle.textAdventure, 20, BLACK);
    drawText("Survival Mode", uiTitle.textSurvival, 20, BLACK);
    drawText("Load Game", uiTitle.textLoad, 20, BLACK);
    drawText("Quit Game", uiTitle.textQuit, 20, BLACK);
}

void sceneTitleKeyHandle(GameVar* gameVar) {
    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) gameVar->selectedTitle = (gameVar->selectedTitle + 3) % 4;
    else if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) gameVar->selectedTitle = (gameVar->selectedTitle + 1) % 4;
    else if (IsKeyPressed(KEY_ENTER)) {
        if (gameVar->selectedTitle == 0) gameVar->sceneNext = S_SELECT;
        else if (gameVar->selectedTitle == 1) gameVar->sceneNext = S_FIELD;
        else if (gameVar->selectedTitle == 3) gameVar->running = FALSE;
    }
}

void sceneTitleMouseHandle(GameVar* gameVar, Vector2 pos, int button) {
    if (button == LEFT) {
        if (CheckCollisionPointRec(pos, uiTitle.buttonAdventure)) gameVar->sceneNext = S_SELECT;
        if (CheckCollisionPointRec(pos, uiTitle.buttonSurvival)) gameVar->sceneNext = S_FIELD;
        if (CheckCollisionPointRec(pos, uiTitle.buttonQuit)) gameVar->running = FALSE;
    }
}

