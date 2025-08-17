#ifndef LOG_H
#define LOG_H

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdarg>

class Log {
public:
    enum Level { DEBUG, INFO, WARN, ERROR };

    static void Create(const std::string& file, bool toConsole, bool append, Level level);
    static void Write(Level level, const char* fmt, ...);

private:
    static inline std::ofstream logFile;
    static inline bool logToConsole = true;
    static inline Level minLevel = INFO;

    static std::string Now();
    static std::string LevelToStr(Level lvl);
};

#define LOG_DEBUG(fmt, ...) Log::Write(Log::DEBUG, fmt, ##__VA_ARGS__)
#define LOG_INFO(fmt, ...)  Log::Write(Log::INFO,  fmt, ##__VA_ARGS__)
#define LOG_WARN(fmt, ...)  Log::Write(Log::WARN,  fmt, ##__VA_ARGS__)
#define LOG_ERROR(fmt, ...) Log::Write(Log::ERROR, fmt, ##__VA_ARGS__)

#endif
