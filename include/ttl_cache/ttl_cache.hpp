#pragma once
#include <chrono>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <unordered_map>
#include <utility>

/**
 * @file ttl_cache.hpp
 * @brief Time-based expiring cache for C++.
 *
 * Header-only TTL cache using steady_clock for safe expiration.
 */

namespace ttl_cache
{

  /**
   * @brief Time-to-live cache with per-key expiration.
   *
   * Stores values with expiration timestamps.
   * `get()` returns nullptr when the key is missing or expired.
   *
   * @tparam Key key type (hashable)
   * @tparam T value type
   * @tparam Clock clock type used for time measurement (default steady_clock)
   */
  template <typename Key, typename T, typename Clock = std::chrono::steady_clock>
  class Cache
  {
  public:
    using time_point = typename Clock::time_point;
    using duration = typename Clock::duration;

    Cache() = default;

    /**
     * @brief Insert or update a key with a TTL duration.
     *
     * @param key key
     * @param value value
     * @param ttl time-to-live duration (must be > 0)
     */
    void put(const Key &key, const T &value, duration ttl)
    {
      if (ttl <= duration::zero())
        throw std::invalid_argument("ttl_cache::Cache::put ttl must be > 0");

      const time_point exp = Clock::now() + ttl;
      map_[key] = Entry{value, exp};
    }

    /**
     * @brief Insert or update a key with a TTL duration (move).
     */
    void put(Key &&key, T &&value, duration ttl)
    {
      if (ttl <= duration::zero())
        throw std::invalid_argument("ttl_cache::Cache::put ttl must be > 0");

      const time_point exp = Clock::now() + ttl;
      map_[std::move(key)] = Entry{std::move(value), exp};
    }

    /**
     * @brief Get a pointer to the stored value if present and not expired.
     *
     * @return pointer to value, or nullptr if missing/expired
     */
    T *get(const Key &key)
    {
      auto it = map_.find(key);
      if (it == map_.end())
        return nullptr;

      if (is_expired(it->second))
      {
        map_.erase(it);
        return nullptr;
      }

      return &it->second.value;
    }

    /**
     * @brief Get a pointer to the stored value (const) if present and not expired.
     */
    const T *get(const Key &key) const
    {
      auto it = map_.find(key);
      if (it == map_.end())
        return nullptr;

      if (Clock::now() >= it->second.expires_at)
        return nullptr;

      return &it->second.value;
    }

    /**
     * @brief Check if a key exists and is not expired.
     */
    bool contains(const Key &key)
    {
      return get(key) != nullptr;
    }

    /**
     * @brief Remove a key.
     * @return true if removed
     */
    bool erase(const Key &key)
    {
      return map_.erase(key) > 0;
    }

    /**
     * @brief Remove all expired entries.
     * @return number of removed entries
     */
    std::size_t cleanup()
    {
      const time_point now = Clock::now();
      std::size_t removed = 0;

      for (auto it = map_.begin(); it != map_.end();)
      {
        if (now >= it->second.expires_at)
        {
          it = map_.erase(it);
          ++removed;
        }
        else
        {
          ++it;
        }
      }

      return removed;
    }

    /**
     * @brief Clear all entries.
     */
    void clear() noexcept
    {
      map_.clear();
    }

    /**
     * @brief Number of stored entries (including possibly expired until cleanup/get).
     *
     * If you want "alive" entries, call cleanup() first.
     */
    std::size_t size() const noexcept
    {
      return map_.size();
    }

    /**
     * @brief True if empty (may include expired entries until cleanup/get).
     */
    bool empty() const noexcept
    {
      return map_.empty();
    }

  private:
    struct Entry
    {
      T value;
      time_point expires_at;
    };

    static bool is_expired(const Entry &e)
    {
      return Clock::now() >= e.expires_at;
    }

  private:
    std::unordered_map<Key, Entry> map_;
  };

} // namespace ttl_cache
