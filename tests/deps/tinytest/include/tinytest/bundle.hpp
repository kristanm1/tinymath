#ifndef TINYTEST_BUNDLE_HPP
#define TINYTEST_BUNDLE_HPP

#include "options.hpp"

#include <cstddef>
#include <vector>

#define TINYTEST_STRINGIFY_IMP(x) #x
#define TINYTEST_STRINGIFY_NAME(name) TINYTEST_STRINGIFY_IMP(name)

#define TINYTEST_BUNDLE(bundle_name)                    \
    static tinytest::Bundle bundle_##bundle_name{       \
        TINYTEST_STRINGIFY_NAME(bundle_name), __FILE__}

#define TINYTEST_TEST_PROTOTYPE(bundle_name, test_name) \
    static void test_##bundle_name##_##test_name(tinytest::TestCase& testCase)

#define TINYTEST_TESTCASE(bundle_name, test_name) \
    static tinytest::TestCase                     \
    testcase_##bundle_name##_##test_name{         \
        &bundle_##bundle_name,                    \
        TINYTEST_STRINGIFY_NAME(test_name),       \
        __LINE__,                                 \
        &test_##bundle_name##_##test_name}

#define TINYTEST_TEST(bundle_name, test_name)        \
    TINYTEST_TEST_PROTOTYPE(bundle_name, test_name); \
    TINYTEST_TESTCASE(bundle_name, test_name);       \
    TINYTEST_TEST_PROTOTYPE(bundle_name, test_name)

#define TINYTEST_REQUIRE(...)                                                           \
    do {                                                                                \
        if (!testCase.callback(static_cast<bool>(__VA_ARGS__), __LINE__, #__VA_ARGS__)) \
            return;                                                                     \
    } while(false)

#define TINYTEST_REQUIRE_THROW(exception, ...)                  \
    do {                                                        \
        bool caught = false;                                    \
        try { (__VA_ARGS__); }                                    \
        catch(exception const&) { caught = true; }              \
        if (!testCase.callback(caught, __LINE__, #__VA_ARGS__)) \
            return;                                             \
    } while(false)

namespace tinytest
{

    struct Options;
    struct Bundle;

    enum class Result
    {
        Passed,
        Exception,
        Empty,
        Failed,
    };

    namespace Labels
    {
        char const* result(Result result);
    }

    struct TestCase
    {
        using function_t = void(*)(TestCase& context);
        
        Bundle*     m_bundle;
        char const* m_name;
        char const* m_expression;
        std::size_t m_line;
        function_t  m_function;
        Result      m_result = Result::Empty;

        TestCase(
            Bundle*     bundle,
            char const* name,
            std::size_t line,
            function_t  function);

        bool callback(bool result, std::size_t line, char const* expression);

        bool isFirstBundle() const;

        void run() { m_function(*this); }

        void display() const;
    };

    struct Bundle
    {
        char const*            m_name;
        char const*            m_file;
        std::vector<TestCase*> m_tests{};

        unsigned m_passedCount = 0;
        unsigned m_emptyCount  = 0;
        bool     m_displayed   = false;

        Bundle(char const* name, char const* file);

        void run(Callbacks::displayTest_t callback);
        void display(std::size_t i, bool previousDisplayed, Callbacks::processFile_t callback) const;

        Result result() const;
    };

}

#endif
