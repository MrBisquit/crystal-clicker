#include <raylib.h>

int main(int argc, char *const *argv) {
    InitWindow(800, 450, "Cystal Clicker");
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetWindowMinSize(800, 450);
    SetTargetFPS(60);

    while(!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground((Color){ 23, 23, 23 });

        EndDrawing();
    }

    return 0;
}