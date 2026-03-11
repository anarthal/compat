// Copyright 2026 Ruben Perez
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

module;

#include <boost/config.hpp>
#include <boost/config/workaround.hpp>
#include <boost/assert.hpp>
#include <boost/throw_exception.hpp>
#include <boost/config/disable_module_warnings.hpp>

export module boost.compat;
import std;

#define BOOST_COMPAT_INTERFACE_UNIT
#define BOOST_IN_MODULE_PURVIEW

#include <boost/compat/type_traits.hpp>
#include <boost/compat/integer_sequence.hpp>
#include <boost/compat/mem_fn.hpp>
#include <boost/compat/invoke.hpp>
#include <boost/compat/bind_front.hpp>
#include <boost/compat/bind_back.hpp>
#include <boost/compat/function_ref.hpp>
#include <boost/compat/to_array.hpp>
#include <boost/compat/latch.hpp>
#include <boost/compat/shared_lock.hpp>
#include <boost/compat/to_underlying.hpp>
#include <boost/compat/move_only_function.hpp>
