#include <ttl_cache/ttl_cache.hpp>

#include <cassert>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

using namespace std::chrono_literals;

static void test_put_get_before_expire()
{
  ttl_cache::Cache<int, std::string> cache;

  cache.put(1, "one", 200ms);

  auto *v = cache.get(1);
  assert(v != nullptr);
  assert(*v == "one");
  assert(cache.contains(1) == true);

  std::cout << "[OK] test_put_get_before_expire\n";
}

static void test_expiration_get_returns_null_and_erases()
{
  ttl_cache::Cache<int, std::string> cache;

  cache.put(1, "one", 50ms);

  std::this_thread::sleep_for(120ms);

  auto *v = cache.get(1);
  assert(v == nullptr);
  assert(cache.contains(1) == false);

  std::cout << "[OK] test_expiration_get_returns_null_and_erases\n";
}

static void test_cleanup_removes_expired()
{
  ttl_cache::Cache<int, std::string> cache;

  cache.put(1, "one", 50ms);
  cache.put(2, "two", 200ms);

  std::this_thread::sleep_for(120ms);

  // At this point key 1 should be expired, key 2 still alive.
  std::size_t removed = cache.cleanup();
  assert(removed == 1);

  assert(cache.get(1) == nullptr);
  auto *v2 = cache.get(2);
  assert(v2 != nullptr);
  assert(*v2 == "two");

  std::cout << "[OK] test_cleanup_removes_expired\n";
}

static void test_erase()
{
  ttl_cache::Cache<int, std::string> cache;

  cache.put(1, "one", 200ms);

  assert(cache.erase(1) == true);
  assert(cache.erase(1) == false);
  assert(cache.get(1) == nullptr);

  std::cout << "[OK] test_erase\n";
}

static void test_move_put()
{
  ttl_cache::Cache<std::string, std::string> cache;

  std::string key = "k";
  std::string value = "v";

  cache.put(std::move(key), std::move(value), 200ms);

  auto *v = cache.get("k");
  assert(v != nullptr);
  assert(*v == "v");

  std::cout << "[OK] test_move_put\n";
}

int main()
{
  test_put_get_before_expire();
  test_expiration_get_returns_null_and_erases();
  test_cleanup_removes_expired();
  test_erase();
  test_move_put();

  std::cout << "All tests passed.\n";
  return 0;
}
