#include "Log.h"

void Log::Create(const std::string& file, bool toConsole, bool append, Level level) {
    logToConsole = toConsole;
    minLevel = level;
    logFile.open(file, append ? std::ios::app : std::ios::trunc);
}

void Log::Write(Level level, const char* fmt, ...) {
    if (level < minLevel) return;

    char buffer[512];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    std::string logLine = "[" + Now() + "] [" + LevelToStr(level) + "] " + buffer;

    if (logToConsole) {
        std::cout << logLine << std::endl;
    }

    if (logFile.is_open()) {
        logFile << logLine << std::endl;
    }
}

std::string Log::Now() {
    time_t t = time(nullptr);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&t));
    return buf;
}

std::string Log::LevelToStr(Level lvl) {
    switch (lvl) {
        case DEBUG: return "DEBUG";
        case INFO:  return "INFO";
        case WARN:  return "WARN";
        case ERROR: return "ERROR";
    }
    return "UNKNOWN";
}
