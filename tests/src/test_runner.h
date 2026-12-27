#pragma once

#include <cstdio>
#include <vector>
#include <string>
#include <functional>
#include <cstdint>

namespace fadub::tests {

struct TestResult {
    std::string name;
    bool passed;
    std::string message;
};

class TestRegistry {
public:
    using TestFn = std::function<bool(std::string& out_msg)>;

    static TestRegistry& instance();

    void register_test(std::string name, TestFn fn);

    int run_all();

private:
    std::vector<std::pair<std::string, TestFn>> m_tests;
};

#define REGISTER_TEST(name)                                                  \
    static bool test_##name(std::string& out_msg);                           \
    struct TestRegistrar_##name {                                            \
        TestRegistrar_##name() {                                             \
            fadub::tests::TestRegistry::instance().register_test(#name,      \
                test_##name);                                                \
        }                                                                    \
    };                                                                       \
    static TestRegistrar_##name g_registrar_##name;                          \
    static bool test_##name(std::string& out_msg)

} // namespace fadub::tests

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            out_msg = "check failed: " #cond;                                \
            return false;                                                    \
        }                                                                    \
    } while (0)
