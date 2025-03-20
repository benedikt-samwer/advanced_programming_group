#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <cassert>

class TestSuite {
private:
    std::string name;
    std::vector<std::pair<std::string, std::function<void()>>> tests;
    int passed = 0;
    int failed = 0;

public:
    TestSuite(const std::string& suiteName) : name(suiteName) {}

    void addTest(const std::string& testName, std::function<void()> testFunc) {
        tests.push_back(std::make_pair(testName, testFunc));
    }

    void run() {
        std::cout << "Running test suite: " << name << std::endl;
        std::cout << "==============================================" << std::endl;

        for (const auto& test : tests) {
            std::cout << "Test: " << test.first << " ... ";
            try {
                test.second();
                std::cout << "PASSED" << std::endl;
                passed++;
            } catch (const std::exception& e) {
                std::cout << "FAILED - " << e.what() << std::endl;
                failed++;
            }
        }

        std::cout << "==============================================" << std::endl;
        std::cout << "Results for " << name << ": " 
                  << passed << " passed, " << failed << " failed" << std::endl;
        std::cout << "==============================================" << std::endl;
    }

    int getPassedCount() const { return passed; }
    int getFailedCount() const { return failed; }
};

// Macros to help with testing
#define TEST_ASSERT(condition) \
    if (!(condition)) { \
        throw std::runtime_error("Assertion failed: " #condition); \
    }

#define TEST_ASSERT_EQUALS(expected, actual) \
    if ((expected) != (actual)) { \
        throw std::runtime_error("Expected " + std::to_string(expected) + \
                                 " but got " + std::to_string(actual)); \
    }

#define TEST_ASSERT_DOUBLES_EQUAL(expected, actual, epsilon) \
    if (std::abs((expected) - (actual)) > (epsilon)) { \
        throw std::runtime_error("Expected " + std::to_string(expected) + \
                                 " but got " + std::to_string(actual) + \
                                 " with epsilon " + std::to_string(epsilon)); \
    }

#endif // TEST_FRAMEWORK_H
