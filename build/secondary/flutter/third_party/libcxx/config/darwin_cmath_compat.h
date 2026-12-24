// Workaround for LLVM 15 libcxx under C++20 with Xcode 26 Apple SDKs:
// Apple's <math.h> omits C99 classification macros when __has_feature(modules)
// is true (which Clang enables under -std=c++20), whereas LLVM 15's <math.h>
// only declares ::isnan/::isinf/::isfinite/::isnormal/::signbit/::fpclassify
// when those macros are defined (and immediately #undefs them).
#if defined(__APPLE__) && defined(__cplusplus) && defined(__has_feature) && \
    __has_feature(modules)
#ifndef fpclassify
#define fpclassify(x) __builtin_fpclassify(FP_NAN, FP_INFINITE, FP_NORMAL, FP_SUBNORMAL, FP_ZERO, (x))
#endif
#ifndef isfinite
#define isfinite(x) __builtin_isfinite(x)
#endif
#ifndef isinf
#define isinf(x) __builtin_isinf(x)
#endif
#ifndef isnan
#define isnan(x) __builtin_isnan(x)
#endif
#ifndef isnormal
#define isnormal(x) __builtin_isnormal(x)
#endif
#ifndef signbit
#define signbit(x) __builtin_signbit(x)
#endif
#endif
