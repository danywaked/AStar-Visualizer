#include "raylib.h"
#include "level.h"


int main(void)
{    
    const int screenWidth = (NodeRow * NodeSize) + NodeSize/4;
    const int screenHeight = (NodeColumn * NodeSize) + NodeSize/4;

    SetConfigFlags(ConfigFlags::FLAG_WINDOW_RESIZABLE | ConfigFlags::FLAG_VSYNC_HINT | ConfigFlags::FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "A* Pathfinding Visualizer");

    StarChaser::moving = LoadTexture("assets/ChaserMove.png");
    StarChaser::idle = LoadTexture("assets/ChaserIdle.png");
    StarChaser::tired = LoadTexture("assets/ChaserTired.png");
    StarChaser::searching = LoadTexture("assets/ChaserSearching.png");
    Level::s_star = LoadTexture("assets/star.png");
    Level::s_tradingpost = LoadTexture("assets/tradingPost.png");
    Level::s_spaceship = LoadTexture("assets/spaceship.png");
    Level::rock = LoadTexture("assets/rock.png");
    Level::path = LoadTexture("assets/path.png");

    Level level;

    level.reset();

    while (!WindowShouldClose())
    {
        level.update();

        BeginDrawing();

        ClearBackground(LIGHTGRAY);

        level.draw();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
