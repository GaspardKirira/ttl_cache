#include <ttl_cache/ttl_cache.hpp>
#include <chrono>
#include <iostream>
#include <string>

using namespace std::chrono_literals;

int main()
{
  ttl_cache::Cache<int, std::string> cache;

  cache.put(1, "one", 5s);

  if (auto *v = cache.get(1))
    std::cout << "1 => " << *v << "\n";
  else
    std::cout << "missing\n";
}
