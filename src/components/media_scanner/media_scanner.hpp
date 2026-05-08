#pragma once

#include <chrono>
#include <string>

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/components/loggable_component_base.hpp>
#include <userver/utils/periodic_task.hpp>

namespace task4_os {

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
};

}  // namespace task4_os