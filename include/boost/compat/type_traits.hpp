#ifndef BOOST_COMPAT_TYPE_TRAITS_HPP_INCLUDED
#define BOOST_COMPAT_TYPE_TRAITS_HPP_INCLUDED

// Copyright 2024 Peter Dimov
// Copyright 2024-2025 Christian Mazakas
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

BOOST_COMPAT_MODULE_EXPORT template<class T> using remove_const_t = typename std::remove_const<T>::type;
BOOST_COMPAT_MODULE_EXPORT template<class T> using remove_cv_t = typename std::remove_cv<T>::type;
BOOST_COMPAT_MODULE_EXPORT template<class T> using remove_reference_t = typename std::remove_reference<T>::type;
BOOST_COMPAT_MODULE_EXPORT template<class T> using remove_cvref_t = remove_cv_t< remove_reference_t<T> >;
BOOST_COMPAT_MODULE_EXPORT template<class T> using remove_pointer_t = typename std::remove_pointer<T>::type;
BOOST_COMPAT_MODULE_EXPORT template<class T> using add_lvalue_reference_t = typename std::add_lvalue_reference<T>::type;
BOOST_COMPAT_MODULE_EXPORT template<class T> using add_rvalue_reference_t = typename std::add_rvalue_reference<T>::type;

BOOST_COMPAT_MODULE_EXPORT template<class T> using decay_t = typename std::decay<T>::type;

BOOST_COMPAT_MODULE_EXPORT template<bool B, class T = void> using enable_if_t = typename std::enable_if<B, T>::type;

BOOST_COMPAT_MODULE_EXPORT template<bool B, class T, class F> using conditional_t = typename std::conditional<B, T, F>::type;

namespace detail {

template<class...> struct make_void
{
    using type = void;
};

} // namespace detail

BOOST_COMPAT_MODULE_EXPORT template<class... T> using void_t = typename detail::make_void<T...>::type;

BOOST_COMPAT_MODULE_EXPORT template<class T> using add_const_t = typename std::add_const<T>::type;

template<class T> struct type_identity
{
    using type = T;
};

} // namespace compat
} // namespace boost

#endif // BOOST_USE_MODULES

#endif // BOOST_COMPAT_TYPE_TRAITS_HPP_INCLUDED
