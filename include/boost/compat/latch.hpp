#ifndef BOOST_COMPAT_LATCH_HPP_INCLUDED
#define BOOST_COMPAT_LATCH_HPP_INCLUDED

// Copyright 2023 Peter Dimov.
// Copyright 2023 Christian Mazakas.
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#include <boost/compat/detail/config.hpp>

#if defined(BOOST_USE_MODULES) && !defined(BOOST_COMPAT_INTERFACE_UNIT)

#ifndef BOOST_IN_MODULE_PURVIEW
import boost.compat;
#endif

#else

#include <boost/assert.hpp>

#include <boost/config/std/climits.hpp>
#include <boost/config/std/condition_variable.hpp>
#include <boost/config/std/mutex.hpp>

namespace boost
{
namespace compat
{

BOOST_COMPAT_MODULE_EXPORT class latch {
private:
  std::ptrdiff_t n_;
  mutable std::mutex m_;
  mutable std::condition_variable cv_;

public:
  inline explicit latch(std::ptrdiff_t expected) : n_{expected}, m_{}, cv_{} {
    BOOST_ASSERT(n_ >= 0);
    BOOST_ASSERT(n_ <= max());
  }

  latch(latch const &) = delete;
  latch &operator=(latch const &) = delete;

  ~latch() = default;

  inline void count_down(std::ptrdiff_t n = 1) {
    std::unique_lock<std::mutex> lk(m_);
    count_down_and_notify(lk, n);
  }

  inline bool try_wait() const noexcept {
    std::unique_lock<std::mutex> lk(m_);
    return is_ready();
  }

  inline void wait() const {
    std::unique_lock<std::mutex> lk(m_);
    wait_impl(lk);
  }

  inline void arrive_and_wait(std::ptrdiff_t n = 1) {
    std::unique_lock<std::mutex> lk(m_);
    bool should_wait = count_down_and_notify(lk, n);
    if (should_wait) {
      wait_impl(lk);
    }
  }

  static constexpr std::ptrdiff_t max() noexcept { return PTRDIFF_MAX; }

private:
  inline bool is_ready() const { return n_ == 0; }

  inline bool count_down_and_notify(std::unique_lock<std::mutex> &lk,
                             std::ptrdiff_t n) {
    BOOST_ASSERT(n <= n_);
    n_ -= n;
    if (n_ == 0) {
      lk.unlock();
      cv_.notify_all();
      return false;
    }

    return true;
  }

  inline void wait_impl(std::unique_lock<std::mutex> &lk) const {
    cv_.wait(lk, [this] { return this->is_ready(); });
  }
};

} // namespace compat
} // namespace boost

#endif // BOOST_USE_MODULES

#endif // #ifndef BOOST_COMPAT_LATCH_HPP_INCLUDED
