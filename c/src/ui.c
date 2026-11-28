#include "ui.h"

UITitle uiTitle = {
    {20, 20}, // textTitle
    {160, 160, 480, 80}, // buttonAdventure
    {180, 180}, // textAdventure
    {160, 240, 480, 80}, // buttonStart
    {180, 260}, // textStart
    {160, 320, 480, 80}, // buttonLoad
    {180, 340}, // textLoad
    {160, 400, 480, 80}, // buttonQuit
    {180, 420}, // textQuit
};

UISelect uiSelect = {
    {20, 20}, // textTitle
    {740, 20, 40, 40}, // buttonBack
    {80, 80, 640, 400}, // buttonRect
    {80, 80}, // buttonStart
    {640, 80}, // buttonSize
    {0, 80}, // buttonStep
    {20, 20}, // textButton
    {80, 500, 80, 80}, // buttonNew
    {180, 500, 80, 80}, // buttonDelete
};

UIField uiField = {
    {20, 560}, // textTutorial
    {740, 20, 40, 40}, // buttonMenu
    {740, 540, 40, 40}, // buttonInventory
};

UIInventory uiInventory = {
    {40, 80, 720, 440}, // rect
    {720, 80, 40, 40}, // buttonClose
};

UIMenu uiMenu = {
    {160, 100, 480, 400}, // rect
    {180, 120}, // textPaused
    {160, 180, 480, 80}, // buttonResume
    {180, 200}, // textResume
    {160, 260, 480, 80}, // buttonGiveUp
    {180, 280}, // textGiveUp
    {160, 340, 480, 80}, // buttonSave
    {180, 360}, // textSave
    {160, 420, 480, 80}, // buttonQuit
    {180, 440}, // textQuit
};
