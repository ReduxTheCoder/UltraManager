#include "file.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

bool is_valid_texture(const std::string &path) {
    std::ifstream file(path, std::ios::binary);
    if (!file)
        return false;

    unsigned char header[8];
    file.read(reinterpret_cast<char *>(header), 8);
    std::streamsize bytes_read = file.gcount();

    // If the file is a .png
    if (bytes_read >= 8) {
        const unsigned char png_sig[8] = {0x89, 0x50, 0x4E, 0x47,
                                          0x0D, 0x0A, 0x1A, 0x0A};

        if (std::equal(header, header + 8, png_sig))
            return true;
    }

    // If the file is a .jpg / .jpeg
    if (bytes_read >= 2 && header[0] == 0xFF && header[1] == 0xD8) {
        file.seekg(-2, std::ios::end);
        if (!file)
            return false;

        unsigned char end[2];
        file.read(reinterpret_cast<char *>(end), 2);
        if (file.gcount() != 2)
            return false;

        return end[0] == 0xFF && end[1] == 0xD9;
    }

    return false;
}

bool is_valid_pattern(const std::string &path) {
    std::cout << "The program can't validate pattern files, so it will check the extension.\n";
    std::filesystem::path file(path);
    std::string ext = file.extension().string();

    return ext == "cgp";
}

bool is_valid_music(const std::string &path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) return false;

    unsigned char header[12] = {};
    file.read(reinterpret_cast<char*>(header), 12);
    std::streamsize bytes_read = file.gcount();
    if (bytes_read < 4) return false;

    // OGG: starts with "OggS"
    if (header[0] == 'O' && header[1] == 'g' &&
        header[2] == 'g' && header[3] == 'S')
        return true;

    // WAV: starts with "RIFF" and bytes 8-11 = "WAVE"
    if (bytes_read >= 12 &&
        header[0] == 'R' && header[1] == 'I' &&
        header[2] == 'F' && header[3] == 'F' &&
        header[8] == 'W' && header[9] == 'A' &&
        header[10] == 'V' && header[11] == 'E')
        return true;

    std::filesystem::path f(path);
    if (f.extension().string() == "mp3") {
        return true;
    }

    return false;
}





















