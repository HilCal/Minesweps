#include "Screens/LogoScreen.hpp"
#include "resource_dir.h"   // utility header for SearchAndSetResourceDir
#include <raylib.h>
#include "MineSweeperModel.hpp"
#include "TileClass.hpp"
#include "Window.hpp"
#include "ScreenManager.hpp"
#include "GameContext.hpp"
#include "BoardView.hpp"    
#include "Input.hpp"
#include <iostream>
#include "Particle.hpp"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

    Mine::GameContext* context;
    Mine::ScreenManager* screenManager;


    void UpdateDrawFrame() {
        screenManager->Update();

        BeginDrawing();

        if (context->game.HasStarted() == true) {
            context->game.RunGame();
        }

        ClearBackground(BLACK);
        screenManager->Draw();
        EndDrawing();
    }

    int main()
    {

        InitWindow((int)Mine::Window::Width, (int)Mine::Window::Height, "MineSweep :)");
        SetTargetFPS(60);
        SetExitKey(KEY_NULL);  // Disable default ESC key exit
        InitAudioDevice();     // Needed before any sound can be loaded or played

        // Find the resources folder and make it the working directory,
        // so assets can be loaded with bare file names like "zombie_0.png".

        SearchAndSetResourceDir("resources");


        // Extra scope so that the context is destroyed before CloseAudioDevice()
        // and CloseWindow().
        {

            // The context owns the game-wide systems and assets. It must be
            // created after InitWindow() and InitAudioDevice() so that textures
            // and sounds can be loaded.

            context = new Mine::GameContext{ Mine::MineModel::Medium };

            screenManager = new Mine::ScreenManager{ *context };

            screenManager->SetInitialScreen<Mine::LogoScreen>("Sweeper Of Mines", 3.0f);

            SetTargetFPS(60);
            while (!WindowShouldClose() && !screenManager->ShouldExit())
            {
                UpdateDrawFrame();
            }

            #if defined(PLATFORM_WEB)
            emscripten_set_main_loop(UpdateDrawFrame,, 0, 1);
            #else
            
            #endif

        } // The screen manager and then the context are destroyed here,
          // which unloads every texture and sound in Assets.

        CloseAudioDevice();
        CloseWindow();

        return 0;
    }


