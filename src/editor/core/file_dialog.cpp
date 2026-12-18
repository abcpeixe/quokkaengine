#include "editor/core/file_dialog.h"
#include "nfd.h"

#include <nfd.hpp>
#include <optional>
#include <string>

std::optional<std::string> FileDialog::OpenFile() {
  NFD::Guard nfdGuard;

  NFD::UniquePath outPath;

  nfdu8filteritem_t filters[] = {{"Project Files", "json,cfg"},
                                 {"All Files", "*"}};

  nfdresult_t result = NFD::OpenDialog(outPath, filters, 2);

  if (result == NFD_OKAY) {
    return std::string(outPath.get());
  }

  if (result == NFD_CANCEL) {
    return std::nullopt;
  }

  return std::nullopt;
}

std::optional<std::string> FileDialog::SaveFile() {
  NFD::Guard nfdGuard;

  NFD::UniquePath outPath;

  nfdu8filteritem_t filters[] = {{"Project Files", "json,cfg"}};

  nfdresult_t result = NFD::SaveDialog(outPath, filters, 1);

  if (result == NFD_OKAY) {
    return std::string(outPath.get());
  }

  if (result == NFD_CANCEL) {
    return std::nullopt;
  }

  return std::nullopt;
}
std::optional<std::string> FileDialog::SelectFolder() {
  NFD::Guard nfdGuard;

  NFD::UniquePath outPath;

  nfdresult_t result = NFD::PickFolder(outPath);

  if (result == NFD_OKAY) {
    return std::string(outPath.get());
  }

  if (result == NFD_CANCEL) {
    return std::nullopt;
  }

  return std::nullopt;
}
