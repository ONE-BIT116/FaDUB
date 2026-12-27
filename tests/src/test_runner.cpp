#include "test_runner.h"

#include <iostream>

namespace fadub::tests {

TestRegistry& TestRegistry::instance() {
    static TestRegistry reg;
    return reg;
}

void TestRegistry::register_test(std::string name, TestFn fn) {
    m_tests.emplace_back(std::move(name), std::move(fn));
}

int TestRegistry::run_all() {
    int passed = 0;
    int failed = 0;
    for (auto const& [name, fn] : m_tests) {
        std::string msg;
        bool ok = fn(msg);
        if (ok) {
            std::printf("  PASS %s\n", name.c_str());
            passed += 1;
        } else {
            std::printf("  FAIL %s: %s\n", name.c_str(), msg.c_str());
            failed += 1;
        }
    }
    std::printf("\nResults: %d passed, %d failed out of %d\n",
                passed, failed, passed + failed);
    return failed == 0 ? 0 : 1;
}

} // namespace fadub::tests
