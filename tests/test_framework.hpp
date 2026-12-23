// Minimal self-registering test framework (no external dependencies, C++11).
#pragma once
#include <functional>
#include <iostream>
#include <string>
#include <vector>

namespace testfw {

struct TestCase {
    std::string suite, name;
    std::function<void()> body;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> r;
    return r;
}

inline int& currentFailures() {
    static int f = 0;
    return f;
}

struct Registrar {
    Registrar(const char* suite, const char* name, std::function<void()> body) {
        registry().push_back({suite, name, body});
    }
};

inline void fail(const char* file, int line, const std::string& msg) {
    ++currentFailures();
    std::cout << "    " << file << ":" << line << ": " << msg << std::endl;
}

} // namespace testfw

#define TEST(suite, name)                                                    \
    static void suite##_##name();                                            \
    static testfw::Registrar reg_##suite##_##name(#suite, #name, suite##_##name); \
    static void suite##_##name()

#define EXPECT_TRUE(cond) \
    do { if (!(cond)) testfw::fail(__FILE__, __LINE__, "EXPECT_TRUE(" #cond ")"); } while (0)

#define EXPECT_EQ(a, b) \
    do { if (!((a) == (b))) testfw::fail(__FILE__, __LINE__, "EXPECT_EQ(" #a ", " #b ")"); } while (0)

#define EXPECT_THROW(stmt, ExType) \
    do { bool caught_ = false; \
         try { stmt; } catch (const ExType&) { caught_ = true; } \
         if (!caught_) testfw::fail(__FILE__, __LINE__, "EXPECT_THROW(" #stmt ", " #ExType ")"); \
    } while (0)
