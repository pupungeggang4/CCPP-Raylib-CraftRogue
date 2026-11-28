#ifndef UI_H
#define UI_H

#include "includes.h"
#include "types.h"

struct UITitle {
    Vector2 textTitle;
    Rectangle buttonAdventure;
    Vector2 textAdventure;
    Rectangle buttonSurvival;
    Vector2 textSurvival;
    Rectangle buttonLoad;
    Vector2 textLoad;
    Rectangle buttonQuit;
    Vector2 textQuit;
};

struct UISelect {
    Vector2 textTitle;
    Rectangle buttonBack;
    Rectangle buttonRect;
    Vector2 buttonStart;
    Vector2 buttonSize;
    Vector2 buttonStep;
    Vector2 textbutton;
    Rectangle buttonNew;
    Rectangle buttonDelete;
};

struct UIField {
    Vector2 textTutorial;
    Rectangle buttonMenu;
    Rectangle buttonInventory;
};

struct UIMenu {
    Rectangle rect;
    Vector2 textPaused;
    Rectangle buttonResume;
    Vector2 textResume;
    Rectangle buttonGiveUp;
    Vector2 textGiveUp;
    Rectangle buttonSave;
    Vector2 textSave;
    Rectangle buttonQuit;
    Vector2 textQuit;
};

struct UIInventory {
    Rectangle rect;
    Rectangle buttonClose;
};

extern UITitle uiTitle;
extern UISelect uiSelect;
extern UIField uiField;
extern UIMenu uiMenu;
extern UIInventory uiInventory;

#endif
