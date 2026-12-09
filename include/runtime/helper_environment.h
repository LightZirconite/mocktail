#ifndef MOCKTAIL_RUNTIME_HELPER_ENVIRONMENT_H_
#define MOCKTAIL_RUNTIME_HELPER_ENVIRONMENT_H_

#include <cstring>
#include <vector>

namespace mocktail::runtime {

// Helpers do not consume FFlag overrides, which may exceed exec's environment
// string limit. Borrow the other entries without changing the parent process.
// The in-game FPS overlay (show_fps) is kept out of helper windows.
inline std::vector<char*> BuildHelperEnvironment(char* const* inherited) {
  constexpr char kOverrides[] = "MOCKTAIL_CLIENT_SETTINGS_OVERRIDES_JSON=";
  constexpr char kShowFps[] = "MOCKTAIL_SHOW_FPS=1";
  constexpr char kMangoHud[] = "MANGOHUD=";
  bool show_fps = false;
  for (char* const* entry = inherited; entry != nullptr && *entry != nullptr;
       ++entry) {
    show_fps = show_fps || std::strcmp(*entry, kShowFps) == 0;
  }
  std::vector<char*> result;
  for (char* const* entry = inherited; entry != nullptr && *entry != nullptr;
       ++entry) {
    if (std::strncmp(*entry, kOverrides, sizeof(kOverrides) - 1) == 0 ||
        (show_fps &&
         std::strncmp(*entry, kMangoHud, sizeof(kMangoHud) - 1) == 0)) {
      continue;
    }
    result.push_back(*entry);
  }
  result.push_back(nullptr);
  return result;
}

}  // namespace mocktail::runtime

#endif  // MOCKTAIL_RUNTIME_HELPER_ENVIRONMENT_H_
