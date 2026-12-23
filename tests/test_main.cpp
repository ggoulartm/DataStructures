#include "test_framework.hpp"

// Usage: ./run_tests [suite-name-filter]
int main(int argc, char** argv) {
    std::string filter = argc > 1 ? argv[1] : "";
    int ran = 0, failed = 0;
    for (const testfw::TestCase& t : testfw::registry()) {
        if (!filter.empty() && t.suite.find(filter) == std::string::npos) continue;
        testfw::currentFailures() = 0;
        try {
            t.body();
        } catch (const std::exception& e) {
            testfw::fail(__FILE__, __LINE__, std::string("unexpected exception: ") + e.what());
        } catch (...) {
            testfw::fail(__FILE__, __LINE__, "unexpected unknown exception");
        }
        ++ran;
        if (testfw::currentFailures() > 0) {
            ++failed;
            std::cout << "[FAIL] " << t.suite << "." << t.name << std::endl;
        } else {
            std::cout << "[ ok ] " << t.suite << "." << t.name << std::endl;
        }
    }
    std::cout << ran - failed << "/" << ran << " tests passed" << std::endl;
    return failed == 0 && ran > 0 ? 0 : 1;
}
