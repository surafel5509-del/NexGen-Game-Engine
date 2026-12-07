#ifndef NEXGEN_CORE_API_H
#define NEXGEN_CORE_API_H

// ---------------------------------------------------------------------------
// Cross-platform symbol visibility macro for the shared engine library.
//
// When building the engine as a shared library on Android/desktop, define
// NEXGEN_CORE_BUILD so that the NEXGEN_API macro marks symbols for export.
// Consumers (including the JNI glue) include this header and get an empty
// macro, i.e. they merely *use* the symbols.
// ---------------------------------------------------------------------------

#if defined(_WIN32)
    #ifdef NEXGEN_CORE_BUILD
        #define NEXGEN_API __declspec(dllexport)
    #else
        #define NEXGEN_API __declspec(dllimport)
    #endif
#elif defined(__GNUC__) || defined(__clang__)
    #ifdef NEXGEN_CORE_BUILD
        #define NEXGEN_API __attribute__((visibility("default")))
    #else
        #define NEXGEN_API
    #endif
#else
    #define NEXGEN_API
#endif

#endif // NEXGEN_CORE_API_H
