#include "Screens/LogoScreen.hpp"
#include "resource_dir.h"   // utility header for SearchAndSetResourceDir
#include <raylib.h>
#include "MineSweeperModel.hpp"
#include "TileClass.hpp"
#include <conio.h>
#include "Window.hpp"
#include "ScreenManager.hpp"
#include "GameContext.hpp"
#include "BoardView.hpp"    
#include "Input.hpp"

    int main()
    {
        

        InitWindow((int)Mine::Window::Width, (int)Mine::Window::Height, "MineSweep :)");
        SetTargetFPS(60);
        SetExitKey(KEY_NULL);  // Disable default ESC key exit
        InitAudioDevice();     // Needed before any sound can be loaded or played

        // Find the resources folder and make it the working directory,
        // so assets can be loaded with bare file names like "zombie_0.png".

        SearchAndSetResourceDir("resources");
        Mine::MineModel model;
        Mine::Input GameInput(model);
        Mine::BoardView view(model);
        Mine::GameManager newGame(view);
        model.SelectDifficulty(model.Medium);
        model.GenerateBoard();
        // Extra scope so that the context is destroyed before CloseAudioDevice()
        // and CloseWindow().
        {
            // The context owns the game-wide systems and assets. It must be
            // created after InitWindow() and InitAudioDevice() so that textures
            // and sounds can be loaded.
            Mine::GameContext context(newGame);

            Mine::ScreenManager screenManager{ context };
            screenManager.SetInitialScreen<Mine::LogoScreen>("Gluttonous Key Smasher", 3.0f);

            while (!WindowShouldClose() && !screenManager.ShouldExit()) {
                screenManager.Update();

                BeginDrawing();

                if (context.game.HasStarted() == true) {
                    GameInput.HandleInput();
                }

                ClearBackground(BLACK);
                screenManager.Draw();
                EndDrawing();
            }
        } // The screen manager and then the context are destroyed here,
          // which unloads every texture and sound in Assets.

        CloseAudioDevice();
        CloseWindow();

        return 0;
    }


