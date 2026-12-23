#pragma once
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

namespace logger {
    class LogCommand {
    public:
        LogCommand() = default;
        virtual ~LogCommand() = default;
        virtual void Print(const std::string& message) = 0;
    };

    class LogToConsole : public LogCommand {
    public:
        void Print(const std::string& message) override;
    };

    class LogToFile : public LogCommand {
    public:
        explicit LogToFile(const std::filesystem::path& filepath);
        void Print(const std::string& message) override;
    private:
        const std::filesystem::path filepath_;
    };

    inline void Print(LogCommand& log_cmd, const std::string& msg) {
        log_cmd.Print(msg);
    }
}