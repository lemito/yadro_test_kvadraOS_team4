#include <filesystem>
#include <fstream>

#include <userver/utest/utest.hpp>
#include "components/scan_util/scan_utility.hpp"

namespace {

struct TempDir {
  std::filesystem::path path;
  TempDir() : path(std::filesystem::temp_directory_path() / "scan_test") {
    std::filesystem::create_directories(path);
  }
  ~TempDir() { std::filesystem::remove_all(path); }
  void touch(const std::string& name) { std::ofstream{path / name}; }
};

}  // namespace

TEST(ScanMediaFiles, EmptyDir) {
  TempDir d;
  auto result = task4_os::ScanMediaFiles(d.path.string());
  EXPECT_TRUE(result.empty());
}

TEST(ScanMediaFiles, DetectsAudioVideoImages) {
  TempDir d;
  d.touch("song.mp3");
  d.touch("clip.mp4");
  d.touch("photo.jpg");
  d.touch("readme.txt");

  auto result = task4_os::ScanMediaFiles(d.path.string());

  ASSERT_EQ(result["audio"].size(), 1u);
  EXPECT_EQ(result["audio"][0], "song.mp3");

  ASSERT_EQ(result["video"].size(), 1u);
  EXPECT_EQ(result["video"][0], "clip.mp4");

  ASSERT_EQ(result["images"].size(), 1u);
  EXPECT_EQ(result["images"][0], "photo.jpg");

  EXPECT_EQ(result.count("txt"), 0u);
}

TEST(ScanMediaFiles, CaseInsensitiveExtension) {
  TempDir d;
  d.touch("TRACK.MP3");
  d.touch("IMAGE.PNG");

  auto result = task4_os::ScanMediaFiles(d.path.string());
  EXPECT_EQ(result["audio"].size(), 1u);
  EXPECT_EQ(result["images"].size(), 1u);
}

TEST(ScanMediaFiles, RecursiveScan) {
  TempDir d;
  std::filesystem::create_directories(d.path / "sub");
  std::ofstream{d.path / "sub" / "deep.wav"};

  auto result = task4_os::ScanMediaFiles(d.path.string());
  ASSERT_EQ(result["audio"].size(), 1u);
  EXPECT_EQ(result["audio"][0], "deep.wav");
}
