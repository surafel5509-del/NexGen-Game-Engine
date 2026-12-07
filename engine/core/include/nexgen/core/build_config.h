#ifndef NEXGEN_CORE_BUILD_CONFIG_H
#define NEXGEN_CORE_BUILD_CONFIG_H

// ---------------------------------------------------------------------------
// Compile-time platform / compiler / configuration detection.
//
// This is the single source of truth for preprocessor switches used across the
// engine. Keeping detection here (and nowhere else) avoids scattered,
// inconsistent #ifdefs in module code.
// ---------------------------------------------------------------------------

// --- Compiler detection -----------------------------------------------------
#if defined(_MSC_VER)
    #define NEXGEN_COMPILER_MSVC _MSC_VER
#elif defined(__clang__)
    #define NEXGEN_COMPILER_CLANG __clang_major__
#elif defined(__GNUC__)
    #define NEXGEN_COMPILER_GCC (__GNUC__ * 100 + __GNUC_MINOR__)
#endif

// --- Platform detection -----------------------------------------------------
#if defined(__ANDROID__)
    #define NEXGEN_PLATFORM_ANDROID
#elif defined(_WIN32)
    #define NEXGEN_PLATFORM_WINDOWS
#elif defined(__APPLE__)
    #define NEXGEN_PLATFORM_APPLE
#elif defined(__linux__)
    #define NEXGEN_PLATFORM_LINUX
#endif

// --- Build configuration ----------------------------------------------------
// NDEBUG is defined by the toolchain in Release builds.
#if defined(NDEBUG)
    #define NEXGEN_CONFIG_RELEASE
#else
    #define NEXGEN_CONFIG_DEBUG
#endif

// --- Endianness (compile-time, best-effort) --------------------------------
#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__)
    #if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
        #define NEXGEN_LITTLE_ENDIAN
    #else
        #define NEXGEN_BIG_ENDIAN
    #endif
#else
    // Safe default for the ARM/x86 targets we ship on.
    #define NEXGEN_LITTLE_ENDIAN
#endif

// Convenience debug-only assert wrapper (no dynamic allocation).
#ifdef NEXGEN_CONFIG_DEBUG
    #include <cassert>
    #define NEXGEN_ASSERT(cond) assert(cond)
#else
    #define NEXGEN_ASSERT(cond) ((void)0)
#endif

#endif // NEXGEN_CORE_BUILD_CONFIG_H
