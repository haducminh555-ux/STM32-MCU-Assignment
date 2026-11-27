#include "global.h"
int redTime = 5, yellowTime = 2, greenTime = 3;
int mode = MODE_AUTO, tempValue = 0, settingSaved = 0;
int roadState[2] = {LIGHT_RED, LIGHT_RED};
int roadCounter[2] = {0, 0};


int phaseState = PHASE_RED_GREEN;
