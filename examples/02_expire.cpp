#include <ttl_cache/ttl_cache.hpp>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

using namespace std::chrono_literals;

int main()
{
  ttl_cache::Cache<int, std::string> cache;

  cache.put(1, "one", 100ms);

  std::this_thread::sleep_for(200ms);

  std::cout << "contains(1): "
            << (cache.contains(1) ? "true" : "false") << "\n";

  std::cout << "get(1): "
            << (cache.get(1) ? "alive" : "expired") << "\n";
}
