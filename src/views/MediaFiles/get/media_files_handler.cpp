#include "media_files_handler.hpp"

#include <userver/formats/json/serialize.hpp>
#include <userver/yaml_config/merge_schemas.hpp>
#include "components/media_cache/media_cache_component.hpp"

namespace task4_os {

MediaFilesHandler::MediaFilesHandler(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : HttpHandlerBase(config, context),
      media_cache_(context.FindComponent<MediaCacheComponent>().GetCache()) {}

std::string MediaFilesHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {
  request.GetHttpResponse().SetContentType("application/json");
  return media_cache_.GetJson();
}

userver::yaml_config::Schema MediaFilesHandler::GetStaticConfigSchema() {
  return userver::yaml_config::MergeSchemas<HttpHandlerBase>(R"(
type: object
description: Media files handler config
additionalProperties: false
properties: {}
)");
}

}  // namespace task4_os
