#include "test_runner.h"

#include <cstdio>

int main() {
    std::printf("FaDUB Engine - Unit Tests\n");
    std::printf("=========================\n\n");
    return fadub::tests::TestRegistry::instance().run_all();
}
