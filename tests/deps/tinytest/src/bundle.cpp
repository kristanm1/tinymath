#include "tinytest/bundle.hpp"
#include "tinytest/tinytest.hpp"

#include <iostream>
#include <cstring>

using namespace tinytest;

namespace
{

    char const* s_outcomeLabel[] = { "[PASS] ", "[EXCP] ", "[TODO] ", "[FAIL] "};

}

char const* Labels::result(Result result)
{
    return s_outcomeLabel[static_cast<int>(result)];
}

TestCase::TestCase(
    Bundle* bundle,
    char const* name,
    std::size_t line,
    function_t function)
    : m_bundle(bundle)
    , m_name(name)
    , m_line(line)
    , m_function(function)
{
    bundle->m_tests.push_back(this);
}

bool TestCase::callback(bool result, std::size_t line, char const* expression)
{
    m_expression = expression;

    if (result)
        m_result = tinytest::Result::Passed;
    else
    {
        m_line   = line;
        m_result = tinytest::Result::Failed;
    }

    return result;
}

bool TestCase::isFirstBundle() const
{
    return TinyTest::instance().m_bundles[0] == m_bundle;
}

void TestCase::display() const
{
    m_bundle->m_displayed = true;

    std::cout << Labels::result(m_result) << m_name;

    if (m_result != Result::Passed)
        std::cout << " at line " << m_line;
    
    if (m_result == Result::Failed)
        std::cout << " | " << m_expression;
    else if (m_result == Result::Exception)
        std::cout << " | exception escaped";
    
    std::cout << '\n';
}

Bundle::Bundle(char const* name, const char* file)
    : m_name(name)
    , m_file(file)
{
    TinyTest::instance().registerBundle(*this);
}

void Bundle::run(Callbacks::displayTest_t callback)
{
    for (auto test : m_tests)
    {
        try
        {
            test->run();
        }
        catch (...)
        {
            test->m_result = Result::Exception;
        }

        switch (test->m_result)
        {
            case Result::Passed:
                m_passedCount++;
                break;
            case Result::Empty:
                m_emptyCount++;
                break;
            case Result::Failed:
            default:
                break;
        }
            
        
        callback(test);
    }
}

void Bundle::display(std::size_t i, bool previousDisplayed, Callbacks::processFile_t callback) const
{
    if (!m_displayed && i > 0 && previousDisplayed)
        std::cout << '\n';

    std::cout << Labels::result(result()) << m_name << " [BUNDLE]";

    if (result() != Result::Passed)
        std::cout << " in file " << callback(m_file);
    
    std::cout << '\n';
}

Result Bundle::result() const
{
    if (m_tests.empty())
        return Result::Empty;

    if (m_tests.size() == m_passedCount)
        return Result::Passed;
    
    if (m_tests.size() == m_passedCount + m_emptyCount)
        return Result::Empty;
    
    return Result::Failed;
}
