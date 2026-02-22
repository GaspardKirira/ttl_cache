#include <ttl_cache/ttl_cache.hpp>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

using namespace std::chrono_literals;

int main()
{
  ttl_cache::Cache<int, std::string> cache;

  cache.put(1, "short", 100ms);
  cache.put(2, "long", 2s);

  std::this_thread::sleep_for(200ms);

  std::size_t removed = cache.cleanup();

  std::cout << "removed: " << removed << "\n";
  std::cout << "has(1): " << (cache.contains(1) ? "yes" : "no") << "\n";
  std::cout << "has(2): " << (cache.contains(2) ? "yes" : "no") << "\n";
}
