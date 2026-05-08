#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

namespace task4_os {

namespace fs = std::filesystem;

inline const std::unordered_map<std::string, std::string>& MediaExtensions() {
  static const std::unordered_map<std::string, std::string> kMap = {
      {".mp3", "audio"},   {".wav", "audio"},   {".flac", "audio"},
      {".aac", "audio"},   {".ogg", "audio"},   {".mp4", "video"},
      {".mkv", "video"},   {".avi", "video"},   {".mov", "video"},
      {".mpg", "video"},   {".mpeg", "video"},  {".jpg", "images"},
      {".jpeg", "images"}, {".png", "images"},  {".gif", "images"},
      {".bmp", "images"},  {".webp", "images"},
  };
  return kMap;
}

inline std::string ExpandHome(const std::string& path) {
  if (path.find("$HOME") == std::string::npos) {
    return path;
  }
  const char* home = std::getenv("HOME");
  if (!home) {
    return path;
  }
  std::string result = path;
  result.replace(result.find("$HOME"), 5, home);
  return result;
}

inline std::unordered_map<std::string, std::vector<std::string>> ScanMediaFiles(
    const std::string& root_path) {
  std::unordered_map<std::string, std::vector<std::string>> categories;

  const auto& ext_map = MediaExtensions();

  for (const auto& entry : fs::recursive_directory_iterator(
           ExpandHome(root_path),
           fs::directory_options::skip_permission_denied)) {
    if (!entry.is_regular_file()) continue;
    auto ext = entry.path().extension().string();
    for (auto& c : ext) c = static_cast<char>(std::tolower(c));
    auto it = ext_map.find(ext);
    if (it != ext_map.end()) {
      categories[it->second].push_back(entry.path().filename().string());
    }
  }
  return categories;
}

}  // namespace task4_os
