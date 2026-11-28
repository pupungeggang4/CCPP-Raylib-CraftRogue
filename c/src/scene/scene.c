#include "scene.h"

void (*sceneReadys[])(GameVar*) = {sceneTitleReady, sceneSelectReady, sceneFieldReady};
void (*sceneUpdates[])(GameVar*) = {sceneTitleUpdate, sceneSelectUpdate, sceneFieldUpdate};
void (*sceneRenders[])(GameVar*) = {sceneTitleRender, sceneSelectRender, sceneFieldRender};
void (*sceneKeyHandles[])(GameVar*) = {sceneTitleKeyHandle, sceneSelectKeyHandle, sceneFieldKeyHandle};
void (*sceneMouseHandles[])(GameVar*, Vector2, int) = {sceneTitleMouseHandle, sceneSelectMouseHandle, sceneFieldMouseHandle};
