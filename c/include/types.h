#ifndef TYPES_H
#define TYPES_H

enum Boolean {FALSE, TRUE};
enum Direction {LEFT, RIGHT, UP, DOWN};
enum SceneName {S_TITLE, S_SELECT, S_FIELD};
enum State {
    ST_NORMAL, ST_INVENTORY,
    ST_SELECT_WORLD, ST_SELECT_CHARACTER, ST_DELETE_WORLD, ST_DELETE_CHARACTER, ST_NEW_WORLD, ST_NEW_CHARACTER
};
enum GameMode {ADVENTURE, SURVIVAL};

typedef struct Asset Asset;
typedef struct GameVar GameVar;
typedef struct UITitle UITitle;
typedef struct UISelect UISelect;
typedef struct UIField UIField;
typedef struct UIInvnetory UIInventory;
typedef struct UIMenu UIMenu;

#endif
