#pragma once

#include <optional>
#include <string>

class FileDialog {
public:
  static std::optional<std::string> OpenFile();
  static std::optional<std::string> SaveFile();
  static std::optional<std::string> SelectFolder();
};
