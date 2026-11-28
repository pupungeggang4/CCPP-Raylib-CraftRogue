#include "scene.h"

#include "asset.h"
#include "ui.h"

#include "save.h"
#include "render.h"
#include "gamevar.h"

void sceneSelectReady(GameVar* gameVar) {
    gameVar->state = ST_SELECT_WORLD;
}

void sceneSelectUpdate(GameVar* gameVar) {

}

void sceneSelectRender(GameVar* gameVar) { 
    drawRect(uiSelect.buttonRect, YELLOW);
    if (gameVar->state == ST_SELECT_WORLD || gameVar->state == ST_DELETE_WORLD) {
        drawText("Select World", uiSelect.textTitle, 20, BLACK);
        for (int i = 0; i < 5; i++) {
            Rectangle rect = {
                uiSelect.buttonStart.x, uiSelect.buttonStart.y + uiSelect.buttonStep.y * i,
                uiSelect.buttonSize.x, uiSelect.buttonSize.y
            };

            if (gameVar->savedWorld[i].valid) drawRect(rect, PINK);
            else drawRect(rect, GRAY);
        }
    } else if (gameVar->state == ST_SELECT_CHARACTER || gameVar->state == ST_DELETE_CHARACTER) {
        drawText("Select Character", uiSelect.textTitle, 20, BLACK);
        for (int i = 0; i < 5; i++) {
            Rectangle rect = {
                uiSelect.buttonStart.x, uiSelect.buttonStart.y + uiSelect.buttonStep.y * i,
                uiSelect.buttonSize.x, uiSelect.buttonSize.y
            };

            if (gameVar->savedCharacter[i].valid) drawRect(rect, PINK);
            else drawRect(rect, GRAY);
        }
    }

    drawTexture(asset.texture[T_ADD], uiSelect.buttonNew);
    drawTexture(asset.texture[T_DELETE], uiSelect.buttonDelete);
    drawTexture(asset.texture[T_BACK], uiSelect.buttonBack);
}

void sceneSelectKeyHandle(GameVar* gameVar) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        if (gameVar->state == ST_SELECT_WORLD) gameVar->sceneNext = S_TITLE;
        else if (gameVar->state == ST_SELECT_CHARACTER) gameVar->state = ST_SELECT_WORLD;
    }
}

void sceneSelectMouseHandle(GameVar* gameVar, Vector2 pos, int button) {
    if (button == LEFT) {
        if (CheckCollisionPointRec(pos, uiSelect.buttonBack)) {
            if (gameVar->state == ST_SELECT_WORLD) gameVar->sceneNext = S_TITLE;
            else if (gameVar->state == ST_SELECT_CHARACTER) gameVar->state = ST_SELECT_WORLD;
        }

        if (gameVar->state == ST_SELECT_WORLD) {
            for (int i = 0; i < 5; i++) {
                Rectangle rect = {
                    uiSelect.buttonStart.x, uiSelect.buttonStart.y + uiSelect.buttonStep.y * i,
                    uiSelect.buttonSize.x, uiSelect.buttonSize.y
                };

                if (CheckCollisionPointRec(pos, rect)) {
                    if (gameVar->savedWorld[i].valid) gameVar->state = ST_SELECT_CHARACTER;
                }
            }

            if (CheckCollisionPointRec(pos, uiSelect.buttonNew)) {
                for (int i = 0; i < 5; i++) {
                    if (!gameVar->savedWorld[i].valid) {
                        gameVar->savedWorld[i].valid = TRUE;
                        saveWrite(gameVar);
                        break;
                    }
                }
            } else if (CheckCollisionPointRec(pos, uiSelect.buttonDelete)) {
                gameVar->state = ST_DELETE_WORLD;
            }
        } else if (gameVar->state == ST_DELETE_WORLD) {
            for (int i = 0; i < 5; i++) {
                Rectangle rect = {
                    uiSelect.buttonStart.x, uiSelect.buttonStart.y + uiSelect.buttonStep.y * i,
                    uiSelect.buttonSize.x, uiSelect.buttonSize.y
                };

                if (CheckCollisionPointRec(pos, rect)) {
                    gameVar->savedWorld[i].valid = FALSE;
                    saveWrite(gameVar);
                }
            }
            gameVar->state = ST_SELECT_WORLD;
        } else if (gameVar->state == ST_SELECT_CHARACTER) {
            for (int i = 0; i < 5; i++) {
                Rectangle rect = {
                    uiSelect.buttonStart.x, uiSelect.buttonStart.y + uiSelect.buttonStep.y * i,
                    uiSelect.buttonSize.x, uiSelect.buttonSize.y
                };

                if (CheckCollisionPointRec(pos, rect)) {
                    if (gameVar->savedCharacter[i].valid) gameVar->sceneNext = S_FIELD;
                }
            }

            if (CheckCollisionPointRec(pos, uiSelect.buttonNew)) {
                for (int i = 0; i < 5; i++) {
                    if (!gameVar->savedCharacter[i].valid) {
                        gameVar->savedCharacter[i].valid = 1;
                        saveWrite(gameVar);
                        break;
                    }
                }
            } else if (CheckCollisionPointRec(pos, uiSelect.buttonDelete)) {
                gameVar->state = ST_DELETE_CHARACTER;
            }
        } else if (gameVar->state == ST_DELETE_CHARACTER) {
            for (int i = 0; i < 5; i++) {
                Rectangle rect = {
                    uiSelect.buttonStart.x, uiSelect.buttonStart.y + uiSelect.buttonStep.y * i,
                    uiSelect.buttonSize.x, uiSelect.buttonSize.y
                };

                if (CheckCollisionPointRec(pos, rect)) {
                    gameVar->savedCharacter[i].valid = FALSE;
                    saveWrite(gameVar);
                }
            }
            gameVar->state = ST_SELECT_CHARACTER;
        }
    }
}

