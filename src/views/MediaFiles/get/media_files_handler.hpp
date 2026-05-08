#pragma once

#include <chrono>
#include <string>

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/concurrent/variable.hpp>
#include <userver/engine/shared_mutex.hpp>
#include <userver/server/handlers/http_handler_base.hpp>
#include <userver/utils/periodic_task.hpp>

namespace task4_os {

class MediaFilesHandler final
    : public userver::server::handlers::HttpHandlerBase {
 public:
  static constexpr std::string_view kName = "handler-media-files";

  MediaFilesHandler(const userver::components::ComponentConfig& config,
                    const userver::components::ComponentContext& context);

  std::string HandleRequestThrow(
      const userver::server::http::HttpRequest&,
      userver::server::request::RequestContext&) const override;

  static userver::yaml_config::Schema GetStaticConfigSchema();

 private:
  void Scan();

  std::string inspecting_path_;
  std::chrono::seconds inspecting_interval_;

  userver::concurrent::Variable<std::string, userver::engine::SharedMutex>
      cached_json_{"{\"audio\":[],\"video\":[],\"images\":[]}"};
  userver::utils::PeriodicTask task_;
};

}  // namespace task4_os
