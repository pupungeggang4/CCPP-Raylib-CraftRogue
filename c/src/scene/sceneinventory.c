#include "scene.h"

#include "ui.h"

#include "render.h"
#include "gamevar.h"

void sceneInventoryReady(GameVar* gameVar) {

}

void sceneInventoryUpdate(GameVar* gameVar) {

}

void sceneInventoryRender(GameVar* gameVar) {
    drawRect(uiInventory.rect, YELLOW);
    drawRect(uiInventory.buttonClose, RED);
}

void sceneInventoryKeyHandle(GameVar* gameVar) {
    if (IsKeyPressed(KEY_I)) gameVar->state = ST_NORMAL;
}

void sceneInventoryMouseHandle(GameVar* gameVar, Vector2 pos, int button) {
    if (button == LEFT) {
        if (CheckCollisionPointRec(pos, uiInventory.buttonClose)) {
            gameVar->state = ST_NORMAL;
        }
    }
}
