#include "media_cache_component.hpp"
#include <userver/yaml_config/merge_schemas.hpp>

#include "services/media_cache.hpp"

namespace task4_os {

MediaCacheComponent::MediaCacheComponent(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : LoggableComponentBase(config, context) {}

MediaCache& MediaCacheComponent::GetCache() { return media_cache_; }

userver::yaml_config::Schema MediaCacheComponent::GetStaticConfigSchema() {
  return userver::yaml_config::MergeSchemas<LoggableComponentBase>(R"(
type: object
description: Media cache component
additionalProperties: false
properties: {}
)");
}

}  // namespace task4_os
