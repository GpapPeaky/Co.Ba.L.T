#include "CBLT_Win.hpp"

namespace CBLT {
    std::string Version = std::string("CoBaLT v2.2.0 Bernadotte");
    
    namespace Win {

        void Init(void) {
            SetTraceLogLevel(LOG_ERROR);

            namespace fs = std::filesystem;

            std::string rsPath = Sys::ResourcePath();
            fs::path assetsDir = fs::path(rsPath) / "assets" / "icon" / "muse.png";

            Image icon = LoadImage(assetsDir.string().c_str());
            
            const UT::ui32 screenWidth = 1720;
            const UT::ui32 screenHeight = 920;
            
            SetConfigFlags(FLAG_WINDOW_RESIZABLE);
            InitWindow(screenWidth, screenHeight, Version.c_str());
            
            SetWindowIcon(icon);
            
            // Free image
            UnloadImage(icon);
            
            SetTargetFPS(180);

            SetExitKey(KEY_NULL); // Disable automatic ESC exit
        }

        void Destroy(void) {
            CloseWindow();
        }

    } // Win
} // CBLT
