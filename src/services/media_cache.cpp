#include "media_cache.hpp"

#include <userver/formats/json/serialize.hpp>
#include <userver/formats/json/value_builder.hpp>

namespace task4_os {

void MediaCache::Update(const Categories& categories) {
  auto locked = categories_cache_.Lock();
  *locked = categories;
}

std::string MediaCache::GetJson() const {
  auto locked = categories_cache_.SharedLock();

  userver::formats::json::ValueBuilder builder(
      userver::formats::common::Type::kObject);
  for (const auto* cat : {"audio", "video", "images"}) {
    userver::formats::json::ValueBuilder arr(
        userver::formats::common::Type::kArray);
    auto it = locked->find(cat);
    if (it != locked->end()) {
      for (const auto& f : it->second) {
        arr.PushBack(f);
      }
    }
    builder[cat] = std::move(arr);
  }

  return userver::formats::json::ToString(builder.ExtractValue());
}

MediaCache::Categories MediaCache::GetCategories() const {
  auto locked = categories_cache_.SharedLock();
  return *locked;
}

}  // namespace task4_os
