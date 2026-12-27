#include <chrono>
#include <filesystem>
#include <format>
#include <pageManager.h>
#include <toolkit/core/external/logger.h>

std::string getTimestampedLogPath() {
  std::chrono::time_point now = std::chrono::system_clock::now();
  return std::format("{:%Y-%m-%d_%H-%M-%S}", now);
}

int main() {
  std::filesystem::path logDir = std::filesystem::current_path() / ".log";
  std::filesystem::path logPath = logDir / (getTimestampedLogPath() + ".log");
  std::filesystem::create_directories(logDir);
  Logger::getInstance().initLog(logPath);
  PageManager pageManager;
  pageManager.run();
  return 0;
}
