#include "scene.h"

#include "asset.h"

#include "ui.h"
#include "render.h"
#include "gamevar.h"

void sceneFieldReady(GameVar* gameVar) {
    gameVar->state = ST_NORMAL;
}

void sceneFieldUpdate(GameVar* gameVar) {

}

void sceneFieldRender(GameVar* gameVar) {
    if (gameVar->state == ST_INVENTORY) {
        sceneInventoryRender(gameVar);
    }

    if (gameVar->menu) {
        sceneMenuRender(gameVar);
    }

    drawTexture(asset.texture[T_MENU], uiField.buttonMenu);
    drawText("[I] Inventory", uiField.textTutorial, 20, BLACK);
    drawTexture(asset.texture[T_MENU], uiField.buttonInventory);
}

void sceneFieldKeyHandle(GameVar* gameVar) {
    if (gameVar->menu) {
        if (IsKeyPressed(KEY_ESCAPE)) gameVar->menu = FALSE;
        sceneMenuKeyHandle(gameVar);
    } else {
        if (IsKeyPressed(KEY_ESCAPE)) gameVar->menu = TRUE;
        if (gameVar->state == ST_NORMAL) {
            if (IsKeyPressed(KEY_I)) gameVar->state = ST_INVENTORY;
        } else if (gameVar->state == ST_INVENTORY) {
            if (IsKeyPressed(KEY_I)) gameVar->state = ST_NORMAL;
            sceneInventoryKeyHandle(gameVar);
        }
    }
}

void sceneFieldMouseHandle(GameVar* gameVar, Vector2 pos, int button) {
    if (gameVar->menu) {
        if (CheckCollisionPointRec(pos, uiField.buttonMenu)) gameVar->menu = FALSE;
        sceneMenuMouseHandle(gameVar, pos, button);
    } else {
        if (CheckCollisionPointRec(pos, uiField.buttonMenu)) gameVar->menu = TRUE;
        if (gameVar->state == ST_NORMAL) {
            if (CheckCollisionPointRec(pos, uiField.buttonInventory)) gameVar->state = ST_INVENTORY;
        } else if (gameVar->state == ST_INVENTORY) {
            if (CheckCollisionPointRec(pos, uiField.buttonInventory)) gameVar->state = ST_NORMAL;
            sceneInventoryMouseHandle(gameVar, pos, button);
        }
    }
}

