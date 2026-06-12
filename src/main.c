#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#include <omp.h>

#include "raylib.h"

#include "utils.h"
#include "state.h"
#include "gol.h"

const int screenWidth = 1200;
const int screenHeight = 800;
int renderWidth;
int renderHeight;
const Color colorLow = (Color){10, 10, 10, 255};
const Color colorMid = (Color){100, 100, 100, 255};
const Color colorHigh = (Color){245, 245, 245, 255};

state_t *init();
void deinit(state_t *);
void loop(state_t *);
void update(state_t *);
void render(state_t *);

void cells(state_t *);

int main(void)
{
    state_t *state = init();
    loop(state);
    deinit(state);
    return 0;
}

state_t *init()
{
    srand(time(NULL));

    state_t *state = malloc(sizeof(state_t));
    state->simWidth = 1024;
    state->simHeight = 1024;
    state->dataBuf0 = malloc(STATE_SIM_N(state));
    state->dataBuf1 = malloc(STATE_SIM_N(state));
    memset(state->dataBuf0, 0, STATE_SIM_N(state));
    memset(state->dataBuf1, 0, STATE_SIM_N(state));
    state->dataNewPtr = &state->dataBuf0;
    state->dataOldPtr = &state->dataBuf1;
    for (int i = 0; i < STATE_SIM_N(state); i++)
    {
        // (*state->dataNewPtr)[i] = (rand() % 4 == 0) ? 255 : 0;
        (*state->dataNewPtr)[i] = MIN(((rand() % 256) + 128), 255);
    }

    InitWindow(screenWidth, screenHeight, "lca");
    SetTargetFPS(144);
    renderWidth = GetScreenWidth();
    renderHeight = GetScreenHeight();

    Image img = {
        .data = *state->dataNewPtr,
        .width = state->simWidth,
        .height = state->simHeight,
        .mipmaps = 1,
        .format = PIXELFORMAT_UNCOMPRESSED_GRAYSCALE,
    };
    state->simTex = LoadTextureFromImage(img);
    SetTextureFilter(state->simTex, TEXTURE_FILTER_POINT);

    return state;
}

void deinit(state_t *state)
{
    UnloadTexture(state->simTex);
    CloseWindow();
    free(state);
}

void loop(state_t *state)
{
    while (!WindowShouldClose())
    {
        update(state);
        render(state);
    }
}

void update(state_t *state)
{
    if (IsWindowResized())
    {
        renderWidth = GetScreenWidth();
        renderHeight = GetScreenHeight();
    }

    char **temp = state->dataNewPtr;
    state->dataNewPtr = state->dataOldPtr;
    state->dataOldPtr = temp;

    cells(state);

    UpdateTexture(state->simTex, *state->dataNewPtr);
}

void render(state_t *state)
{
    BeginDrawing();
    ClearBackground(colorLow);

    DrawTextureEx(state->simTex, (Vector2){0, 0}, 0.0f, 2.0f, WHITE);

    int fps = GetFPS();
    Vector2 mousePos = GetMousePosition();
    char fpsBuf[64] = {0};
    char mouseXBuf[64] = {0};
    char mouseYBuf[64] = {0};
    snprintf(fpsBuf, sizeof(fpsBuf), "fps: %d", fps);
    snprintf(mouseXBuf, sizeof(mouseXBuf), "mouse x: %.2f", mousePos.x);
    snprintf(mouseYBuf, sizeof(mouseYBuf), "mouse y: %.2f", mousePos.y);
    DrawText(fpsBuf, 10, 10, 20, colorHigh);
    DrawText(mouseXBuf, 10, 40, 20, colorHigh);
    DrawText(mouseYBuf, 10, 70, 20, colorHigh);

    DrawLine(mousePos.x, 0, mousePos.x, renderHeight, colorMid);
    DrawLine(0, mousePos.y, renderWidth, mousePos.y, colorMid);

    EndDrawing();
}
