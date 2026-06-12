#include "gol.h"
#include "utils.h"
#include <stdio.h>

#define ALIVE(cell) ((unsigned char)cell == 255)
#define DECAY 1

static inline char next_cell(unsigned char cell, int neighbors)
{
    int alive = ALIVE(cell);
    if (alive)
        return (neighbors == 2 || neighbors == 3) ? 255 : MAX(cell - DECAY, 0);
    return (neighbors == 3) ? 255 : MAX(cell - DECAY, 0);
}

void cells(state_t *state)
{
    int w = state->simWidth;
    int h = state->simHeight;
    char *old = *state->dataOldPtr;
    char *new = *state->dataNewPtr;

#pragma omp parallel for schedule(static)
    for (int y = 1; y < h - 1; y++)
    {
        for (int x = 1; x < w - 1; x++)
        {
            int idx = y * w + x;
            int live = ALIVE(old[idx - w - 1]) + ALIVE(old[idx - w]) + ALIVE(old[idx - w + 1]) + ALIVE(old[idx - 1]) + ALIVE(old[idx + 1]) + ALIVE(old[idx + w - 1]) + ALIVE(old[idx + w]) + ALIVE(old[idx + w + 1]);

            new[idx] = next_cell(old[idx], live);
        }
    }

    for (int x = 0; x < w; x++)
    {
        int idx = x;
        int live = 0;
        if (x > 0)
        {
            if (ALIVE(old[idx - 1]))
                live++;
        }
        if (x < w - 1)
        {
            if (ALIVE(old[idx + 1]))
                live++;
        }
        if (ALIVE(old[idx + w]))
            live++;
        if (x > 0)
        {
            if (ALIVE(old[idx + w - 1]))
                live++;
        }
        if (x < w - 1)
        {
            if (ALIVE(old[idx + w + 1]))
                live++;
        }
        new[idx] = next_cell(old[idx], live);
    }

    for (int x = 0; x < w; x++)
    {
        int idx = (h - 1) * w + x;
        int live = 0;
        if (x > 0)
        {
            if (ALIVE(old[idx - 1]))
                live++;
        }
        if (x < w - 1)
        {
            if (ALIVE(old[idx + 1]))
                live++;
        }
        if (ALIVE(old[idx - w]))
            live++;
        if (x > 0)
        {
            if (ALIVE(old[idx - w - 1]))
                live++;
        }
        if (x < w - 1)
        {
            if (ALIVE(old[idx - w + 1]))
                live++;
        }
        new[idx] = next_cell(old[idx], live);
    }

    for (int y = 1; y < h - 1; y++)
    {
        int idx = y * w;
        int live = 0;
        if (ALIVE(old[idx - w]))
            live++;
        if (ALIVE(old[idx - w + 1]))
            live++;
        if (ALIVE(old[idx + 1]))
            live++;
        if (ALIVE(old[idx + w]))
            live++;
        if (ALIVE(old[idx + w + 1]))
            live++;
        new[idx] = next_cell(old[idx], live);
    }

    for (int y = 1; y < h - 1; y++)
    {
        int idx = y * w + w - 1;
        int live = 0;
        if (ALIVE(old[idx - w]))
            live++;
        if (ALIVE(old[idx - w - 1]))
            live++;
        if (ALIVE(old[idx - 1]))
            live++;
        if (ALIVE(old[idx + w]))
            live++;
        if (ALIVE(old[idx + w - 1]))
            live++;
        new[idx] = next_cell(old[idx], live);
    }
}
