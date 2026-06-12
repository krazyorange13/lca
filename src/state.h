#ifndef STATE_H
#define STATE_H

#include "raylib.h"

typedef struct
{
    int simWidth;
    int simHeight;
    char *dataBuf0;
    char *dataBuf1;
    char **dataNewPtr;
    char **dataOldPtr;
    Texture2D simTex;
} state_t;

#define STATE_SIM_N(state) (state->simWidth * state->simHeight)

#endif
