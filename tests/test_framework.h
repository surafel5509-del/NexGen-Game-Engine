#pragma once
// ---------------------------------------------------------------------------
// Minimal, dependency-free test harness for the NexGen engine.
//
// Rationale: this keeps Phase-1 verification buildable with nothing but a
// C++20 toolchain (no network fetch of GoogleTest etc.).  It supports:
//   NEXGEN_TEST(name)        define a test case
//   NEXGEN_CHECK(cond)       boolean assertion
//   NEXGEN_CHECK_EQ(a, b)    equality assertion
//   run_all()                execute all registered tests, return exit code
//
// Tests self-register through static initialisation, so tests/main.cpp only has
// to call nexgen::test::run_all().
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <exception>
#include <functional>
#include <string>
#include <vector>

namespace nexgen {
namespace test {

struct TestCase {
    const char* name;
    std::function<void()> fn;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> r;
    return r;
}
inline int& failures() { static int f = 0; return f; }
inline int& checks()   { static int c = 0; return c; }

struct Registrar {
    Registrar(const char* name, std::function<void()> fn) {
        registry().push_back({name, std::move(fn)});
    }
};

inline int run_all() {
    for (const auto& t : registry()) {
        std::fprintf(stdout, "[ RUN      ] %s\n", t.name);
        try {
            t.fn();
        } catch (const std::exception& e) {
            failures()++;
            std::fprintf(stderr, "  EXCEPTION in %s: %s\n", t.name, e.what());
        } catch (...) {
            failures()++;
            std::fprintf(stderr, "  EXCEPTION in %s: <unknown>\n", t.name);
        }
        std::fprintf(stdout, "[ END      ] %s\n", t.name);
    }
    std::fprintf(stdout,
        "\n========================================\n"
        "  %d checks, %d failures\n"
        "========================================\n",
        checks(), failures());
    return failures() == 0 ? 0 : 1;
}

} // namespace test
} // namespace nexgen

#define NEXGEN_TEST_CONCAT_INNER(a, b) a##b
#define NEXGEN_TEST_CONCAT(a, b) NEXGEN_TEST_CONCAT_INNER(a, b)

#define NEXGEN_TEST(name)                                                       \
    static void name();                                                         \
    static ::nexgen::test::Registrar NEXGEN_TEST_CONCAT(_reg_, __LINE__)(        \
        #name, name);                                                           \
    static void name()

#define NEXGEN_CHECK(cond)                                                      \
    do {                                                                        \
        ::nexgen::test::checks()++;                                             \
        if (!(cond)) {                                                          \
            ::nexgen::test::failures()++;                                       \
            std::fprintf(stderr, "  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        }                                                                       \
    } while (0)

#define NEXGEN_CHECK_EQ(a, b)                                                   \
    do {                                                                        \
        ::nexgen::test::checks()++;                                             \
        const auto _va = (a);                                                   \
        const auto _vb = (b);                                                   \
        if (!(_va == _vb)) {                                                    \
            ::nexgen::test::failures()++;                                       \
            std::fprintf(stderr, "  FAIL %s:%d: %s == %s\n",                     \
                         __FILE__, __LINE__, #a, #b);                           \
        }                                                                       \
    } while (0)
