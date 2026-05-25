#ifndef CORAMUX_MACROS_HPP
#define CORAMUX_MACROS_HPP

#include <coramux/details/compiler.hpp>
#include <coramux/details/platform.hpp>
#include <coramux/details/version.hpp>
#include <coramux/details/warnings.hpp>

#if defined(_MSC_VER)
#define CORAMUX_FORCE_INLINE __forceinline
#define CORAMUX_NOINLINE __declspec(noinline)
#define CORAMUX_UNREACHABLE() __assume(false)
#else
#define CORAMUX_FORCE_INLINE inline __attribute__((always_inline))
#define CORAMUX_NOINLINE __attribute__((noinline))
#define CORAMUX_UNREACHABLE() __builtin_unreachable()
#endif

#define CORAMUX_STRINGIFY_IMPL(x) #x
#define CORAMUX_STRINGIFY(x) CORAMUX_STRINGIFY_IMPL(x)

#define CORAMUX_VERSION_CHECK(major, minor, patch) \
    (((major) * 1000000) + ((minor) * 1000) + (patch))

#endif // CORAMUX_MACROS_HPP
