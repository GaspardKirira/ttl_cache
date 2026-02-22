# ttl_cache

Time-based expiring cache for modern C++.

`ttl_cache` stores values with a configurable time-to-live (TTL).
Expired entries are automatically ignored and can be cleaned up
manually.

Designed for performance-sensitive systems that require predictable
expiration behavior.

## Why ttl_cache?

Unlike a simple `std::unordered_map`, this cache:

-   Associates each key with an expiration time
-   Uses `std::chrono::steady_clock` for safe time measurement
-   Returns `nullptr` when a key is expired
-   Supports explicit cleanup of expired entries
-   Is fully header-only

Perfect for:

-   API response caching
-   Session/token storage
-   Rate limiting systems
-   Temporary object caching

## Installation

### Using Vix Registry

``` bash
vix add gaspardkirira/ttl_cache
vix deps
```

### Manual

Clone the repository:

``` bash
git clone https://github.com/GaspardKirira/ttl_cache.git
```

Add the `include/` directory to your project.

## Quick Example

``` cpp
#include <ttl_cache/ttl_cache.hpp>
#include <chrono>
#include <iostream>

using namespace std::chrono_literals;

int main()
{
  ttl_cache::Cache<int, std::string> cache;

  cache.put(1, "one", 5s);

  if (auto* v = cache.get(1))
    std::cout << "1 => " << *v << "\n";
}
```

## Expiration Example

``` cpp
#include <ttl_cache/ttl_cache.hpp>
#include <chrono>
#include <thread>
#include <iostream>

using namespace std::chrono_literals;

int main()
{
  ttl_cache::Cache<int, std::string> cache;

  cache.put(1, "short", 100ms);

  std::this_thread::sleep_for(200ms);

  std::cout << "contains(1): "
            << (cache.contains(1) ? "true" : "false") << "\n";
}
```

## Features

-   Header-only
-   C++17 compatible
-   Per-key TTL
-   Uses `steady_clock`
-   O(1) average lookup
-   Manual cleanup support
-   Move-aware insertion

## API Overview

``` cpp
Cache<Key, T> cache;

cache.put(key, value, ttl);
cache.get(key);        // returns T* or nullptr
cache.contains(key);
cache.erase(key);
cache.cleanup();
cache.clear();
```

## Time Behavior

Expiration is based on `std::chrono::steady_clock`.

This means:

-   Safe against system clock changes
-   Monotonic time measurement
-   Reliable expiration in long-running systems

## Notes on Cleanup

Expired entries are removed automatically when:

-   `get()` is called on an expired key

You can also manually purge all expired entries:

``` cpp
cache.cleanup();
```

## Tests

Run:

``` bash
vix build
vix tests
```

## License

MIT License\
Copyright (c) Gaspard Kirira

