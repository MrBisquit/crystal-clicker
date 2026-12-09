#include <game.h>
#include <raylib.h>

int render_btn(Rectangle rect, const char *text) {
    bool collide = CheckCollisionPointRec(GetMousePosition(), rect);

    if(collide) {
        DrawRectangle(rect.x, rect.y, rect.width, rect.height, (Color){ 80, 80, 80, 0xFF });
        //SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);

        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)) return 1;
    } else {
        DrawRectangle(rect.x, rect.y, rect.width, rect.height, (Color){ 70, 70, 70, 0xFF });
        //SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    }

    int x = (rect.width / 2) - (MeasureText(text, 15) / 2);
    int y = (rect.height / 2) - (15 / 2);

    DrawText(text, rect.x + x, rect.y + y, 15, (Color){ 0xFF, 0xFF, 0xFF, 0xFF });

    return 0;
}

void render_save(int i, int x, int y, int w, int h) {
    DrawRectangle(x, y, w, h, (Color){ 50, 50, 50, 0xFF });

    char buffer[6];
    sprintf(buffer, "Save %d", i);

    DrawText(buffer, x + 15, y + 15, 25, (Color){ 0xFF, 0xFF, 0xFF, 0xFF });

    Rectangle overwrite = {
        .x = 0, // Calculated after
        .y = y + 5,
        .width = 100,
        .height = h - 10
    };
    overwrite.x = (x + w) - overwrite.width - 5;

    Rectangle load = {
        .x = 0, // Calculated after
        .y = y + 5,
        .width = 70,
        .height = h - 10
    };
    load.x = (x + w) - load.width - overwrite.width - 10;

    if(render_btn(overwrite, "Overwrite")) {
        current_renderer = &game_renderer;
    }

    if(render_btn(load, "Load")) {
        current_renderer = &game_renderer;
    }
}

void saves_renderer_render() {
    ClearBackground((Color){ 23, 23, 23 });

    DrawText("Pick a save", 50, 50, 30, (Color){ 0xFF, 0xFF, 0xFF, 0xFF });

    for(int i = 0; i < 5; i++) {
        render_save(
            i,
            50,
            50 + 40 + (10 * i) /* Padding */ + (50 * i) /* Other saves */,
            GetRenderWidth() - 100,
            50
        );
    }
}

game_render_t saves_renderer = {
    .render = saves_renderer_render
};