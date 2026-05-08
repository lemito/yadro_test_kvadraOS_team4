#include "media_files_handler.hpp"

#include <userver/formats/json/serialize.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/testsuite/tasks.hpp>
#include <userver/yaml_config/merge_schemas.hpp>

#include "components/scan_util/scan_utility.hpp"

namespace task4_os {

MediaFilesHandler::MediaFilesHandler(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : HttpHandlerBase(config, context),
      inspecting_path_(config["inspecting-path"].As<std::string>("./")) {
  const auto interval =
      std::chrono::seconds(config["inspecting-interval"].As<int>(30));
  userver::utils::StartPeriodicTask(
      task_, "media-files-scan",
      userver::utils::PeriodicTask::Settings(
          interval,
          userver::utils::Flags{userver::utils::PeriodicTask::Flags::kNow} |
              userver::utils::PeriodicTask::Flags::kStrong),
      [this] { Scan(); }, userver::testsuite::GetTestsuiteTasks(context));
}

void MediaFilesHandler::Scan() {
  auto categories = ScanMediaFiles(inspecting_path_);

  userver::formats::json::ValueBuilder builder(
      userver::formats::common::Type::kObject);
  for (const auto* cat : {"audio", "video", "images"}) {
    userver::formats::json::ValueBuilder arr(
        userver::formats::common::Type::kArray);
    auto it = categories.find(cat);
    if (it != categories.end()) {
      for (const auto& f : it->second) arr.PushBack(f);
    }
    builder[cat] = std::move(arr);
  }

  auto locked = cached_json_.Lock();
  *locked = userver::formats::json::ToString(builder.ExtractValue());
}

std::string MediaFilesHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {
  request.GetHttpResponse().SetContentType("application/json");
  auto locked = cached_json_.SharedLock();
  return *locked;
}

userver::yaml_config::Schema MediaFilesHandler::GetStaticConfigSchema() {
  return userver::yaml_config::MergeSchemas<HttpHandlerBase>(R"(
type: object
description: Media files handler config
additionalProperties: false
properties:
    inspecting-path:
        type: string
        description: Directory to scan for media files
    inspecting-interval:
        type: integer
        description: Scan interval in seconds
)");
}

}  // namespace task4_os
