#include "media_scanner.hpp"

#include <filesystem>
#include <fstream>

#include <userver/formats/json/serialize.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/logging/log.hpp>
#include <userver/testsuite/tasks.hpp>
#include <userver/testsuite/testpoint.hpp>
#include <userver/testsuite/testsuite_support.hpp>
#include <userver/yaml_config/merge_schemas.hpp>
#include "components/scan_util/scan_utility.hpp"

namespace task4_os {

namespace {

userver::formats::json::Value BuildJson(
    const std::unordered_map<std::string, std::vector<std::string>>& cats) {
  userver::formats::json::ValueBuilder builder(
      userver::formats::common::Type::kObject);
  for (const auto* cat : {"audio", "video", "images"}) {
    userver::formats::json::ValueBuilder arr(
        userver::formats::common::Type::kArray);
    auto it = cats.find(cat);
    if (it != cats.end()) {
      for (const auto& f : it->second) arr.PushBack(f);
    }
    builder[cat] = std::move(arr);
  }
  return builder.ExtractValue();
}

}  // namespace

MediaScanner::MediaScanner(const userver::components::ComponentConfig& config,
                           const userver::components::ComponentContext& context)
    : LoggableComponentBase(config, context),
      inspecting_path_(config["inspecting-path"].As<std::string>("$HOME")),
      inspecting_interval_(
          std::chrono::seconds(config["inspecting-interval"].As<int>(30))),
      output_file_(
          config["output-file"].As<std::string>("$HOME/.media_files")) {
  userver::utils::StartPeriodicTask(
      task_, "media-scanner",
      userver::utils::PeriodicTask::Settings(
          std::chrono::seconds(inspecting_interval_)),
      [this] { ScanAndWrite(); },
      userver::testsuite::GetTestsuiteTasks(context));
}

void MediaScanner::ScanAndWrite() {
  auto categories = ScanMediaFiles(inspecting_path_);
  std::string json_str =
      userver::formats::json::ToString(BuildJson(categories));

  const std::string actual_output = ExpandHome(output_file_);

  std::filesystem::path p(actual_output);
  if (!p.parent_path().empty())
    std::filesystem::create_directories(p.parent_path());

  std::string tmp_file = actual_output + ".tmp";
  {
    std::ofstream ofs(tmp_file);
    if (!ofs) {
      LOG_ERROR() << "Cannot write to " << tmp_file;
      return;
    }
    ofs << json_str;
  }
  std::filesystem::rename(tmp_file, actual_output);
  LOG_INFO() << "Media file list written to " << actual_output;
}

userver::yaml_config::Schema MediaScanner::GetStaticConfigSchema() {
  return userver::yaml_config::MergeSchemas<LoggableComponentBase>(R"(
type: object
description: Media scanner periodic task
additionalProperties: false
properties:
    inspecting-path:
        type: string
        description: Directory to scan
    inspecting-interval:
        type: integer
        description: Scan interval in seconds
    output-file:
        type: string
        description: Path to output JSON file
)");
}

}  // namespace task4_os
