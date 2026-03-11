#ifndef BOOST_COMPAT_TO_UNDERLYING_HPP_INCLUDED
#define BOOST_COMPAT_TO_UNDERLYING_HPP_INCLUDED

// Copyright 2025 Braden Ganetsky
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#if defined(BOOST_USE_MODULES) && !defined(BOOST_COMPAT_INTERFACE_UNIT)

#ifndef BOOST_IN_MODULE_PURVIEW
import boost.compat;
#endif

#else

#include <boost/compat/detail/config.hpp>
#include <boost/config/std/type_traits.hpp>

namespace boost {
namespace compat {

BOOST_COMPAT_MODULE_EXPORT template <class E>
constexpr typename std::underlying_type<E>::type to_underlying(E e) noexcept
{
    return static_cast<typename std::underlying_type<E>::type>(e);
}

}  // namespace compat
}  // namespace boost

#endif // BOOST_USE_MODULES

#endif  // BOOST_COMPAT_TO_UNDERLYING_HPP_INCLUDED
