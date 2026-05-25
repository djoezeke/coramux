#ifndef CORAMUX_DETAILS_WARNINGS_HPP
#define CORAMUX_DETAILS_WARNINGS_HPP

#if defined(_MSC_VER)
#define CORAMUX_WARNING_PUSH __pragma(warning(push))
#define CORAMUX_WARNING_POP __pragma(warning(pop))
#define CORAMUX_WARNING_DISABLE(x) __pragma(warning(disable : x))
#else
#define CORAMUX_WARNING_PUSH
#define CORAMUX_WARNING_POP
#define CORAMUX_WARNING_DISABLE(x)
#endif

#endif // CORAMUX_DETAILS_WARNINGS_HPP
