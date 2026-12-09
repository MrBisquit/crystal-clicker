#include <game.h>
#include <raylib.h>

void game_renderer_render() {
    ClearBackground((Color){ 23, 23, 23 });

    // All this renderer does is split the screen into its sections

    int w = GetRenderWidth();
    int h = GetRenderHeight();

    Rectangle purchase = {
        .x = 0,
        .y = 0,
        .width = (w / 6) * 2,
        .height = h
    };
    DrawRectangle(
        purchase.x,
        purchase.y,
        purchase.width,
        purchase.height,
        (Color){ 64, 64, 64, 0xFF }
    );

    Rectangle main = {
        .x = purchase.width,
        .y = 0,
        .width = w - purchase.width,
        .height = h
    };
}

game_render_t game_renderer = {
    .render = game_renderer_render
};