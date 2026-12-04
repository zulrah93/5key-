#include <rhythm_game_t.hpp>

int main(int argument_count, char** arguments)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "5Key++");
    SetTargetFPS(TARGET_FRAMERATE);

    rhythm_game_t game;
    
    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            game.on_update();
            game.on_render();
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
