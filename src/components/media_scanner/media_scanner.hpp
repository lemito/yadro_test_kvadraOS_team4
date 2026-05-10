#pragma once

#include <chrono>
#include <string>

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/components/loggable_component_base.hpp>
#include <userver/utils/periodic_task.hpp>

#include "services/media_cache.hpp"

namespace task4_os {

class MediaCacheComponent;

class MediaScanner final : public userver::components::LoggableComponentBase {
 public:
  static constexpr std::string_view kName = "media-scanner";

  MediaScanner(const userver::components::ComponentConfig& config,
               const userver::components::ComponentContext& context);

  static userver::yaml_config::Schema GetStaticConfigSchema();

 private:
  void ScanAndWrite();

  std::string inspecting_path_;
  std::chrono::seconds inspecting_interval_;
  std::string output_file_;
  userver::utils::PeriodicTask task_;
  userver::engine::TaskProcessor& fs_task_processor_;
  MediaCache& media_cache_;
};

}  // namespace task4_os
