#include "CBLT_Font.hpp"

namespace CBLT {
    EditorFont::EditorFont(void) :
        size(20),
        f()
    {}

    EditorFont::~EditorFont(void) {}

    std::vector<UT::i32> EditorFont::BuildGlyphSet(void) {
        std::vector<UT::i32> glyphs;
    
        // Basic ASCII
        for (int i = 32; i < 127; i++) {
            glyphs.push_back(i);
        }
    
        // Box Drawing ─ │ ┌ ┐ └ ┘ etc.
        for (int i = 0x2500; i <= 0x257F; i++) {
            glyphs.push_back(i);
        }
    
        // Block Elements ░ ▒ ▓ █
        for (int i = 0x2580; i <= 0x259F; i++) {
            glyphs.push_back(i);
        }
    
        return glyphs;
    }

    UT::b EditorFont::Load(std::string fontName) {
        auto glyphs = BuildGlyphSet();
    
        f = LoadFontEx(
            fontName.c_str(),
            size,
            glyphs.data(),
            (UT::i32)glyphs.size()
        );

        if (f.texture.id == 0) {
            UE::Log("FAILED TO LOAD FONT: " + fontName + "\n");
            UE::Log("LOADING DEFAULT <DG_One.ttf>\n");

            return false;
        }
    
        SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);

        name = fontName; // Saved for resizing

        return true;
    }

    void EditorFont::Config(void) {
        advanceMap.clear();
        for (UT::i32 g = 0; g < this->f.glyphCount; g++)
            this->advanceMap[this->f.glyphs[g].value] = this->f.glyphs[g].advanceX;
    }

    std::vector<UT::i32> EditorFont::Utf8ToCodepoints(const std::string& str) {
        std::vector<UT::i32> cps;
        for(size_t i = 0; i < str.size(); ) {
            unsigned char c = str[i];
            UT::i32 cp = 0;
            UT::i32 len = 0;
    
            if(c < 0x80) { cp = c; len = 1; }
            else if((c & 0xE0) == 0xC0) { cp = c & 0x1F; len = 2; }
            else if((c & 0xF0) == 0xE0) { cp = c & 0x0F; len = 3; }
            else if((c & 0xF8) == 0xF0) { cp = c & 0x07; len = 4; }
    
            for(UT::i32 j = 1 ; j < len ; j++) {
                cp = (cp << 6) | (str[i + j] & 0x3F);
            }
    
            cps.push_back(cp);
            i += len;
        }
        return cps;
    }

    std::vector<UT::i32> EditorFont::Utf8ToCodepoints(const std::string_view str) {
        std::vector<UT::i32> cps;
        cps.reserve(str.size()); // approximate reserve
    
        for(size_t i = 0; i < str.size(); ) {
            unsigned char c = str[i];
            UT::i32 cp = 0;
            UT::i32 len = 0;
    
            if(c < 0x80) { cp = c; len = 1; }
            else if((c & 0xE0) == 0xC0) { cp = c & 0x1F; len = 2; }
            else if((c & 0xF0) == 0xE0) { cp = c & 0x0F; len = 3; }
            else if((c & 0xF8) == 0xF0) { cp = c & 0x07; len = 4; }
    
            for(UT::i32 j = 1; j < len; j++) {
                cp = (cp << 6) | (str[i + j] & 0x3F);
            }
    
            cps.push_back(cp);
            i += len;
        }
    
        return cps;
    }

    EditorFont gFont;
    EditorFont gConsoleFont;
    EditorFont gTopBarFont;
    EditorFont gFileQueueFont;

    void LoadFonts(std::string rp) {
        namespace fs = std::filesystem;

        fs::path configPath = fs::path(rp) / "options" / "fonts.cbltconf";
        fs::path assetPath  = fs::path(rp) / "assets"  / "font";             // Load assets

        std::ifstream in(configPath);

        if (!in.is_open()) {
            UE::Log("FAILED TO OPEN FONT CONFIG: " + configPath.string() + "\n");

            return;
        }

        std::string line;
        bool inBlock = false;

        while (std::getline(in, line)) {
            line = UF::Trim(line);

            if (line.empty())
                continue;

            if (line[0] == '!')
                continue;

            // Block seperator
            if (line == "%fonts") {
                if (!inBlock) {
                    inBlock = true;
                } else {
                    break;
                }
                
                continue;
            }

            size_t delimPos = line.find(':');

            if (delimPos == std::string::npos) {
                UE::Log("INVALID FONT CONFIG LINE: " + line + "\n");
                continue;
            }

            std::string token = UF::Trim(line.substr(0, delimPos));
            std::string value = UF::Trim(line.substr(delimPos + 1));

            std::stringstream ss(value);

            std::string fontName;
            int fontSize = 0;

            if (!(ss >> fontName >> fontSize)) {
                UE::Log("INVALID FONT ENTRY: " + line + "\n");
                continue;
            }

            fs::path fontPath = assetPath / (fontName + ".ttf");
            fs::path defaultPath = assetPath / "DG_One.ttf";

            if (token == "TEXT_FONT") {
                gFont.size = fontSize;
                if (!gFont.Load(fontPath.string())) {
                    gFont.Load(defaultPath.string());
                }

                Utils::gDbgFile << fontPath.string() << std::endl;
            }
            else if (token == "CONSOLE_FONT") {
                gConsoleFont.size = fontSize;
                if(!gConsoleFont.Load(fontPath.string())) {
                    gConsoleFont.Load(defaultPath.string());
                }

                Utils::gDbgFile << fontPath.string() << std::endl;
            }
            else if (token == "TOPBAR_FONT") {
                gTopBarFont.size = fontSize;
                if (!gTopBarFont.Load(fontPath.string())) {
                    gTopBarFont.Load(defaultPath.string());
                }

                Utils::gDbgFile << fontPath.string() << std::endl;
            }
            else if (token == "FQ_FONT") {
                gFileQueueFont.size = fontSize;
                if (!gFileQueueFont.Load(fontPath.string())) {
                    gFileQueueFont.Load(defaultPath.string());
                }

                Utils::gDbgFile << fontPath.string() << std::endl;
            } 
            else {
                UE::Log("UNKNOWN FONT TOKEN: " + token + "\n");

                // fs::path defaultPath = assetPath / "DG_One.ttf";
                // gFont.Load(defaultPath.string());
                // gConsoleFont.Load(defaultPath.string());
                // gTopBarFont.Load(defaultPath.string());
                // gFileQueueFont.Load(defaultPath.string());

                // Utils::gDbgFile << defaultPath.string() << std::endl;                
            }


            // Load configs
            gFont.Config();
            gConsoleFont.Config();
            gTopBarFont.Config();

            CBLT::FileMargins::UI::TOP_BAR_HEIGHT = gTopBarFont.size;

            gFileQueueFont.Config();

            UE::Log("LOADED " + fontName + " " + std::to_string(fontSize));
        }
    }
} // CBLT
