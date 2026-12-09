#include <game.h>
#include <raylib.h>

void error_renderer_render() {
    ClearBackground((Color){ 255, 23, 23 });

    DrawRectangle(100, 100, 605, 45, (Color){ 128, 23, 23, 0xFF });
    DrawRectangleLines(100, 100, 605, 45, (Color){ 200, 23, 23, 0xFF });

    DrawText("Something went wrong, try restarting the game.", 110, 110, 25, (Color){ 255, 255, 255, 0xFF });
}

game_render_t error_renderer = {
    .render = error_renderer_render
};