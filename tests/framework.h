// Minimal self-registering test framework (C++17, header-only, zero dependencies).
// TEST(name) { CHECK(...); } — all linked test files register into one runner.
#pragma once
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

struct TestCase { const char* name; void (*fn)(); };
inline std::vector<TestCase>& TestRegistry() { static std::vector<TestCase> r; return r; }
struct TestRegistrar { TestRegistrar(const char* n, void (*f)()) { TestRegistry().push_back({n, f}); } };

inline int g_checkCount = 0;
inline int g_failCount = 0;
inline bool g_currentFailed = false;

#define TEST(name) \
    static void test_##name(); \
    static TestRegistrar reg_##name(#name, &test_##name); \
    static void test_##name()

inline void TestFail(const char* file, int line, const std::string& msg) {
    ++g_failCount;
    g_currentFailed = true;
    std::printf("    FAIL %s:%d  %s\n", file, line, msg.c_str());
}

#define CHECK(cond) do { ++g_checkCount; \
    if (!(cond)) TestFail(__FILE__, __LINE__, "CHECK(" #cond ")"); } while (0)

#define CHECK_MSG(cond, fmt, ...) do { ++g_checkCount; \
    if (!(cond)) { char _b[512]; std::snprintf(_b, sizeof _b, "CHECK(%s): " fmt, #cond, __VA_ARGS__); \
        TestFail(__FILE__, __LINE__, _b); } } while (0)

#define CHECK_EQ_INT(a, b) do { ++g_checkCount; long long _a = (long long)(a), _b = (long long)(b); \
    if (_a != _b) { char _m[256]; std::snprintf(_m, sizeof _m, "%s == %s: %lld vs %lld", #a, #b, _a, _b); \
        TestFail(__FILE__, __LINE__, _m); } } while (0)

#define CHECK_NEAR(a, b, tol) do { ++g_checkCount; double _a = (a), _b = (b), _t = (tol); \
    if (!(std::fabs(_a - _b) <= _t)) { char _m[256]; \
        std::snprintf(_m, sizeof _m, "|%s - %s| <= %s: %.10g vs %.10g (diff %.4g, tol %.4g)", \
                      #a, #b, #tol, _a, _b, _a - _b, _t); \
        TestFail(__FILE__, __LINE__, _m); } } while (0)

#define CHECK_IN(x, lo, hi) do { ++g_checkCount; double _x = (x), _l = (lo), _h = (hi); \
    if (!(_x >= _l && _x <= _h)) { char _m[256]; \
        std::snprintf(_m, sizeof _m, "%s in [%s, %s]: %.10g not in [%.10g, %.10g]", \
                      #x, #lo, #hi, _x, _l, _h); \
        TestFail(__FILE__, __LINE__, _m); } } while (0)

#define CHECK_NAN(x) do { ++g_checkCount; double _x = (x); \
    if (!std::isnan(_x)) { char _m[256]; \
        std::snprintf(_m, sizeof _m, "isnan(%s): got %.10g", #x, _x); \
        TestFail(__FILE__, __LINE__, _m); } } while (0)

inline int RunAllTests(int argc, char** argv) {
    const char* filter = argc > 1 ? argv[1] : nullptr;
    int run = 0, failed = 0;
    for (const auto& t : TestRegistry()) {
        if (filter && !std::strstr(t.name, filter)) continue;
        ++run;
        g_currentFailed = false;
        std::printf("[ RUN  ] %s\n", t.name);
        t.fn();
        if (g_currentFailed) { ++failed; std::printf("[ FAIL ] %s\n", t.name); }
        else std::printf("[  OK  ] %s\n", t.name);
    }
    std::printf("\n%d test(s) run, %d check(s), %d failure(s)%s\n",
                run, g_checkCount, g_failCount,
                filter ? " (filtered)" : "");
    if (run == 0) { std::printf("NO TESTS MATCHED\n"); return 2; }
    return g_failCount ? 1 : 0;
}
