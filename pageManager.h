#pragma once

#include <memory>

class NcursesStyleManager;

class PageManager {
public:
  PageManager();
  ~PageManager();

  void run();

private:
  std::unique_ptr<NcursesStyleManager> styles_;
};
