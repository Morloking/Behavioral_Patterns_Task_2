#include "logger.h"

#include <filesystem>
#include <fstream>
#include <string>

namespace logger {

	void LogToConsole::Print(const std::string& message) {
        std::cout << message << "\n";
    }


    LogToFile::LogToFile(const std::filesystem::path& filepath) : filepath_(filepath) {}

    void LogToFile::Print(const std::string& message) {
        std::ofstream file(filepath_, std::ios::app);
        if (file.is_open()) {
            file << message << "\n";
        }
    }
}

