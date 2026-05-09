#pragma once

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/components/loggable_component_base.hpp>

#include "services/media_cache.hpp"

namespace task4_os {

class MediaCacheComponent final
    : public userver::components::LoggableComponentBase {
 public:
  static constexpr std::string_view kName = "media-cache";

  MediaCacheComponent(const userver::components::ComponentConfig& config,
                      const userver::components::ComponentContext& context);

  MediaCache& GetCache();

  static userver::yaml_config::Schema GetStaticConfigSchema();

 private:
  MediaCache media_cache_;
};

}  // namespace task4_os
