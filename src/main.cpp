#include "file.hpp"
#include <exception>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

namespace terminal {
inline void clear() { std::cout << "\x1b[2J\x1b[H"; }
} // namespace terminal

void get_asset_type(std::string *input_path) {
    std::cout << "Asset types:\n";
    std::cout << "  Texture (t)\n";
    std::cout << "  Pattern (p)\n";
    std::cout << "  Music   (m)\n";
    std::cout << "Input asset type: ";
    std::string type;
    std::cin >> type;

    if (type != "t" && type != "p" && type != "m") {
        throw std::runtime_error("Invalid input\n");
    }

    *input_path = type;
}

void get_file_path(std::string *input_path) {
    std::cout << "Input file path: ";
    std::string path;
    std::cin >> path;

    if (!std::filesystem::exists(path)) {
        throw std::runtime_error(
            "Invalid path. Are you sure the file exists?\n");
    }

    if (!std::filesystem::is_regular_file(path)) {
        throw std::runtime_error(
            "Detected folder, not file, please enter a file\n");
    }

    *input_path = path;
}

std::filesystem::path get_cb_path() {
    std::cout << "Finding your ULTRAKILL CyberGrind folder...\n";

    std::filesystem::path path;

#if defined(_WIN32) || defined(_WIN64)
    path = "C:\\Program Files "
           "(x86)\\Steam\\steamapps\\common\\ULTRAKILL\\Cybergrind\\";
#elif defined(__linux__) || defined(__APPLE__)
    const char *home = getenv("HOME");
    if (home) {
#if defined(__linux__)
        path = std::filesystem::path(home) / ".steam" / "steam" / "steamapps" /
               "common" / "ULTRAKILL" / "Cybergrind";
#elif defined(__APPLE__)
        path = std::filesystem::path(home) / "Library" / "Application Support" /
               "Steam" / "steamapps" / "common" / "ULTRAKILL" / "Cybergrind";
#endif
    } else {
        path.clear(); // fallback if HOME is not set
    }
#else
    path.clear(); // Unknown OS
#endif

    if (!std::filesystem::exists(path)) {
        throw std::runtime_error("ULTRAKILL's CyberGrind folder wasn't found! "
                                 "Are you sure the game is installed?\n");
    }

    if (!std::filesystem::is_directory(path)) {
        throw std::runtime_error("The found ULTRAKILL CyberGrind folder is a "
                                 "file, not a directory.\n");
    }

    return path;
}

int main(int argc, const char **argv) {
    terminal::clear();

    std::string status = "\n";

    while (true) {
        terminal::clear();
        std::cout << status;

        std::cout << "Select an option:\n";
        std::cout << "  - Add an asset (a)\n";
        std::cout << "  - Quit program (q)\n";
        std::cout << "\nSelect your option: ";

        std::string input;
        std::cin >> input;

        if (input == "q")
            return 0;
        else if (input == "a") {
            std::string file_path;
            while (file_path.empty()) {
                try {
                    get_file_path(&file_path);
                } catch (const std::exception &e) {
                    status = e.what();
                    // terminal::clear();
                    std::cout << status;
                }
            }

            std::filesystem::path cb_path;

            try {
                cb_path = get_cb_path();
                status = "ULTRAKILL CyberGrind folder:\n" +
                         cb_path.string() + "\n\n";
            } catch (const std::exception &e) {
                status = e.what();
            }

            std::string asset_type;
            while (asset_type.empty()) {
                try {
                    get_asset_type(&asset_type);
                } catch (const std::exception &e) {
                    status = e.what();
                    // terminal::clear();
                    std::cout << status;
                }
            }

            if (asset_type == "t") {
                if (!is_valid_texture(file_path)) {
                    status = "Invalid asset, asset isn't a .png/.jpg/.jpeg\n";
                    continue;
                }
                std::filesystem::copy_file(file_path, cb_path / "Textures" / std::filesystem::path(file_path).filename());
            }
            if (asset_type == "p") {
                if (!is_valid_pattern(file_path)) {
                    status = "Invalid asset, asset isn't a .cbp\n";
                    continue;
                }
                std::filesystem::copy_file(file_path, cb_path / "Patterns" / std::filesystem::path(file_path).filename());
            }
            if (asset_type == "m") {
                if (!is_valid_music(file_path)) {
                    status = "Invalid asset, asset isn't a .wav/.mp3/.ogg\n";
                    continue;
                }
                std::filesystem::copy_file(file_path, cb_path / "Music" / std::filesystem::path(file_path).filename());
            }
            
        } else {
            status = "Invalid option, please press a valid key\n";
        }
    }
}
