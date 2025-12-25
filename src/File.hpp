#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

namespace impt {

    static std::string file_to_string(const char* filename, bool debug = true) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            if (debug) std::cout << "Failed to open " << filename << ".\n";
            return "";
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        file.close();

        return buffer.str();
    }

}