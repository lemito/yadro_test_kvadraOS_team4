#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include <userver/concurrent/variable.hpp>
#include <userver/engine/shared_mutex.hpp>

namespace task4_os {

class MediaCache {
 public:
  using Categories = std::unordered_map<std::string, std::vector<std::string>>;

  void Update(const Categories& categories);
  std::string GetJson() const;
  Categories GetCategories() const;

 private:
  userver::concurrent::Variable<Categories, userver::engine::SharedMutex>
      categories_cache_;
};

}  // namespace task4_os
