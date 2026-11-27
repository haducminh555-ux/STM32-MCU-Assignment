#ifndef GLOBAL_H
#define GLOBAL_H
#include "scheduler.h"
#define MS_TO_TICKS(ms) ((ms) / TICK_MS)
#define MODE_AUTO 1
#define MODE_SET_RED 2
#define MODE_SET_YELLOW 3
#define MODE_SET_GREEN 4
#define MODE_PHASE 5
#define MODE_DHT20 6

#define PHASE_RED_GREEN 0
#define PHASE_RED_YELLOW 1
#define PHASE_GREEN_RED 2
#define PHASE_YELLOW_RED 3
#define ROAD_MAIN 0
#define ROAD_SIDE 1
#define LIGHT_RED 0
#define LIGHT_GREEN 1
#define LIGHT_YELLOW 2
#define LIGHT_OFF 3
extern int redTime, yellowTime, greenTime;
extern int mode, tempValue, settingSaved;
extern int phaseState;
extern int roadState[2], roadCounter[2];
#endif
