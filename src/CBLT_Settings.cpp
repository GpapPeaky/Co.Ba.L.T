#include "CBLT_Settings.hpp"

namespace CBLT {
    static std::string Trim(const std::string& str) {
        size_t start = str.find_first_not_of(" \t\r\n");
        size_t end   = str.find_last_not_of(" \t\r\n");

        return (start == std::string::npos) ? "" : str.substr(start, end - start + 1);
    }

    void EditorSettings::ReadSettings(void) {
        namespace fs = std::filesystem;
    
        fs::path base = fs::path(Sys::ResourcePath());

        fs::path settingsPath = base / "options" / "settings.cbltconf";

        Utils::gDbgFile << ("READING SETTINGS FROM " + settingsPath.string() + " \n");
    
        if (!fs::exists(settingsPath)) {
            // Optional log
            std::cerr << ("NO SETTINGS FILE FOUND " + settingsPath.string() + "\n");
            return;
        }
    
        std::ifstream in(settingsPath);
    
        if (!in.is_open()) {
            std::cerr << ("FAILED TO OPEN SETTINGS FILE: " + settingsPath.string() + "\n");
            return;
        }
    
        std::string line;
        bool inBlock = false;
    
        while (std::getline(in, line)) {
            line = Trim(line);
    
            if (line.empty()) continue;

            if (line.at(0) == '!') continue;
            
            // Block seperator
            if (line == "%settings") {
                if (!inBlock) {
                    inBlock = true;
                } else {
                    break;
                }
                
                continue;
            }

            // Delimeter
            size_t delimPos = line.find(':');

            // Token
            std::string token = "";
            std::string value = "";

            // Valid string
            if (delimPos != std::string().npos) {
                token = Trim(line.substr(0, delimPos));
                value = Trim(line.substr(delimPos + 1, line.length()));

                if (token == "USER_TERMINAL_POSIX") {
                    this->OPTION_POSIX_Term = value;

                    Utils::gDbgFile << ("READ SETTING " + token + " AS " + value + "\n");
                }
                else if (token == "USER_TERMINAL_WIN32") {
                    this->OPTION_WIN32_Term = value;

                    Utils::gDbgFile << ("READ SETTING " + token + " AS " + value + "\n");
                }
                else if (token == "TAB_SIZE") {
                    int v = 0; // Avoid std::stoi(...), throws exceptions -> Ass function.
                    if (std::sscanf(value.c_str(), "%d", &v) == 1) {
                        this->OPTION_TabSize = v;
                    } else {
                        std::cerr << ("INVALID TAB SIZE VALUE AT LINE: " + line + " DEFAULTING TO 4\n");
                        this->OPTION_TabSize = 4;
                    }

                    Utils::gDbgFile << ("READ SETTING " + token + " AS " + value + "\n");
                }
                else if (token == "PALETTE") {
                    this->OPTION_Palette = value;

                    Utils::gDbgFile << ("READ SETTING " + token + " AS " + value + "\n");
                }
                else if (token == "CURSOR_SYMBOL") {
                    // this->OPTION_CursorSymbol = value;

                    Utils::gDbgFile << ("READ SETTING " + token + " AS " + value + "\n");
                    
                    if      (value == "UNDERSCORE")  { this->OPTION_CursorSymbol = CursorSymbol::NON_ASCII_UNDERSCORE; }
                    else if (value == "BOX")         { this->OPTION_CursorSymbol = CursorSymbol::NON_ASCII_BOX;        }
                    else if (value == "LINE")        { this->OPTION_CursorSymbol = CursorSymbol::NON_ASCII_LINE;       }
                    else if (value == "HOLLOW")      { this->OPTION_CursorSymbol = CursorSymbol::NON_ASCII_HOLLOW_BOX; }
                    else {
                        std::cerr << ("INVALID CURSOR SYMBOL TOKEN AT LINE: " + line + " SELECT ONE OF THESE: \'BOX\', \'LINE\', \'HOLLOW\', \'UNDERSCORE\'\n");
                    }
                }
                else if (token == "ANIM_FILE_CURSOR_PROFILE") {
                    Utils::gDbgFile << ("READ SETTING " + token + " AS " + value + "\n");
                    
                    this->OPTION_ANIM_FileCursor = ReadAnimationFile(value);

                    Utils::gDbgFile << ("FILE CURSOR ANIMATION PROFILE: \n");
                    Utils::gDbgFile << ("\t    Damping:   " + std::to_string(this->OPTION_ANIM_FileCursor.damping) + "\n");
                    Utils::gDbgFile << ("\t    Speed:     " + std::to_string(this->OPTION_ANIM_FileCursor.speed) + "\n");
                    Utils::gDbgFile << ("\t    Overshoot: " + std::to_string(this->OPTION_ANIM_FileCursor.overshoot) + "\n");
                    Utils::gDbgFile << ("\t    Stiffness: " + std::to_string(this->OPTION_ANIM_FileCursor.stiffness) + "\n");
                }
                else if (token == "ANIM_CONSOLE_CURSOR_PROFILE") {
                    Utils::gDbgFile << ("READ SETTING " + token + " AS " + value + "\n");
                    
                    this->OPTION_ANIM_ConsoleCursor = ReadAnimationFile(value);

                    Utils::gDbgFile << ("CONSOLE CURSOR ANIMATION PROFILE: \n");
                    Utils::gDbgFile << ("\t    Damping:   " + std::to_string(this->OPTION_ANIM_ConsoleCursor.damping) + "\n");
                    Utils::gDbgFile << ("\t    Speed:     " + std::to_string(this->OPTION_ANIM_ConsoleCursor.speed) + "\n");
                    Utils::gDbgFile << ("\t    Overshoot: " + std::to_string(this->OPTION_ANIM_ConsoleCursor.overshoot) + "\n");
                    Utils::gDbgFile << ("\t    Stiffness: " + std::to_string(this->OPTION_ANIM_ConsoleCursor.stiffness) + "\n");
                }
                else if (token == "ANIM_FQ_PROFILE") {
                    Utils::gDbgFile << ("READ SETTING " + token + " AS " + value + "\n");
                    
                    this->OPTION_ANIM_FQ = ReadAnimationFile(value);

                    Utils::gDbgFile << ("FILE QUEUE ANIMATION PROFILE: \n");
                    Utils::gDbgFile << ("\t    Damping:   " + std::to_string(this->OPTION_ANIM_FQ.damping) + "\n");
                    Utils::gDbgFile << ("\t    Speed:     " + std::to_string(this->OPTION_ANIM_FQ.speed) + "\n");
                    Utils::gDbgFile << ("\t    Overshoot: " + std::to_string(this->OPTION_ANIM_FQ.overshoot) + "\n");
                    Utils::gDbgFile << ("\t    Stiffness: " + std::to_string(this->OPTION_ANIM_FQ.stiffness) + "\n");
                }
                else if (token == "ANIM_CONSOLE_PROFILE") {
                    Utils::gDbgFile << ("READ SETTING " + token + " AS " + value + "\n");
                    
                    this->OPTION_ANIM_Console = ReadAnimationFile(value);

                    Utils::gDbgFile << ("CONSOLE ANIMATION PROFILE: \n");
                    Utils::gDbgFile << ("\t    Damping:   " + std::to_string(this->OPTION_ANIM_Console.damping) + "\n");
                    Utils::gDbgFile << ("\t    Speed:     " + std::to_string(this->OPTION_ANIM_Console.speed) + "\n");
                    Utils::gDbgFile << ("\t    Overshoot: " + std::to_string(this->OPTION_ANIM_Console.overshoot) + "\n");
                    Utils::gDbgFile << ("\t    Stiffness: " + std::to_string(this->OPTION_ANIM_Console.stiffness) + "\n");
                }
                else if (token == "ANIM_CONSOLE_CONTENT_PROFILE") {
                    Utils::gDbgFile << ("READ SETTING " + token + " AS " + value + "\n");
                    
                    this->OPTION_ANIM_ConsoleContent = ReadAnimationFile(value);

                    Utils::gDbgFile << ("CONSOLE CONTENT ANIMATION PROFILE: \n");
                    Utils::gDbgFile << ("\t    Damping:   " + std::to_string(this->OPTION_ANIM_ConsoleContent.damping) + "\n");
                    Utils::gDbgFile << ("\t    Speed:     " + std::to_string(this->OPTION_ANIM_ConsoleContent.speed) + "\n");
                    Utils::gDbgFile << ("\t    Overshoot: " + std::to_string(this->OPTION_ANIM_ConsoleContent.overshoot) + "\n");
                    Utils::gDbgFile << ("\t    Stiffness: " + std::to_string(this->OPTION_ANIM_ConsoleContent.stiffness) + "\n");
                }
                else if  (token == "AUDIO") {
                    if (value == "ON" || value == "on" || value == "On" || value == "oN" || value == "1") {
                        this->OPTION_AudioToggle = true;

                        Utils:: gDbgFile << ("READ SETTING: " + token + " AS " + value + "\n");
                    } else { // Default is off
                        this->OPTION_AudioToggle = false;

                        Utils:: gDbgFile << ("READ SETTING: " + token + " AS OFF\n");
                    }
                }
                else {
                    std::cerr <<  ("INVALID SETTINGS TOKEN AT LINE: " + line + "\n");
                } 
            } else {
                std::cerr << ("INVALID SETTINGS SYNTAX AT LINE: " + line + "\n");
            }
            
            if (!inBlock) continue;
        }
    }

    EditorSettings gSettings;
}