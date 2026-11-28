#include "asset.h"

Asset asset = {0};

void assetLoad(Asset* asset) {
    asset->texture[T_ARROW] = LoadTexture("asset/image/arrow.png");
    asset->texture[T_BACK] = LoadTexture("asset/image/back.png");
    asset->texture[T_MENU] = LoadTexture("asset/image/menu.png");
    asset->texture[T_ADD] = LoadTexture("asset/image/add.png");
    asset->texture[T_DELETE] = LoadTexture("asset/image/delete.png");
}

void assetDispose(Asset* asset) {
    for (int i = 0; i < 100; i++) {
        if (asset->texture[i].id > 0) {
            UnloadTexture(asset->texture[i]);
        }
    }
}
