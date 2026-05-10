#include "media_scanner.hpp"

#include <filesystem>
#include <fstream>

#include <userver/engine/async.hpp>
#include <userver/formats/json/serialize.hpp>
#include <userver/logging/log.hpp>
#include <userver/testsuite/tasks.hpp>
#include <userver/utils/async.hpp>
#include <userver/yaml_config/merge_schemas.hpp>
#include "components/media_cache/media_cache_component.hpp"
#include "components/scan_util/scan_utility.hpp"

namespace task4_os {

MediaScanner::MediaScanner(const userver::components::ComponentConfig& config,
                           const userver::components::ComponentContext& context)
    : LoggableComponentBase(config, context),
      inspecting_path_(
          ExpandHome(config["inspecting-path"].As<std::string>("./"))),
      inspecting_interval_(
          std::chrono::seconds(config["inspecting-interval"].As<int>(30))),
      output_file_(
          ExpandHome(config["output-file"].As<std::string>("./.media_files"))),
      fs_task_processor_(context.GetTaskProcessor("fs-task-processor")),
      media_cache_(context.FindComponent<MediaCacheComponent>().GetCache()) {
  // ScanAndWrite();
  userver::utils::StartPeriodicTask(
      task_, "media-scanner",
      userver::utils::PeriodicTask::Settings(
          std::chrono::seconds(inspecting_interval_),
          userver::utils::PeriodicTask::Flags::kNow),
      [this] { ScanAndWrite(); },
      userver::testsuite::GetTestsuiteTasks(context));
}

void MediaScanner::ScanAndWrite() {
  userver::utils::Async(
      fs_task_processor_, "media-scanner/scan-and-write",
      [this] {
        LOG_INFO() << "Scanning media files in " << inspecting_path_;
        auto categories = ScanMediaFiles(inspecting_path_);
        media_cache_.Update(categories);

        std::string json_str = media_cache_.GetJson();

        std::filesystem::path p(output_file_);
        if (!p.parent_path().empty())
          std::filesystem::create_directories(p.parent_path());

        std::string tmp_file = output_file_ + ".tmp";
        {
          std::ofstream ofs(tmp_file);
          if (!ofs) {
            LOG_ERROR() << "Cannot write to " << tmp_file;
            return;
          }
          ofs << json_str;
        }
        std::filesystem::rename(tmp_file, output_file_);
        LOG_INFO() << "Media file list written to " << output_file_;
      })
      .Get();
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
