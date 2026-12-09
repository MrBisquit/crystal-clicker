#pragma once

#include <stddef.h>
#include <stdio.h>

/// @brief Renderable, everything that renders should be based on this
typedef struct game_render {
    void (*render)();
} game_render_t;

extern game_render_t *current_renderer;

extern game_render_t error_renderer;
extern game_render_t saves_renderer;
extern game_render_t game_renderer;