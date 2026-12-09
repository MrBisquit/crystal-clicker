#include <raylib.h>
#include <game.h>

game_render_t *current_renderer = NULL;

int main(int argc, char *const *argv) {
    InitWindow(800, 450, "Cystal Clicker");
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetWindowMinSize(800, 450);
    SetTargetFPS(60);

    current_renderer = &saves_renderer;

    while(!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground((Color){ 23, 23, 23 });

        DrawFPS(10, 10);

        if(current_renderer == NULL) {
            current_renderer = &error_renderer;
        } else {
            current_renderer->render();
        }

        EndDrawing();
    }

    return 0;
}