#include "tinytest/options.hpp"
#include "tinytest/bundle.hpp"

#include <iostream>

using namespace tinytest;

Callbacks::processFile_t Callbacks::getCallback(ProcessFile file)
{
    static processFile_t callbacks[] = {
        [](char const* file){
            std::size_t pos = 0;
            for (std::size_t i = 0; file[i] != '\0'; i++)
                if (file[i] == '\\' || file[i] == '/')
                    pos = i + 1;
            
            return file + pos;
        },
        [](char const* file){
            return file;
        }
    };

    return callbacks[static_cast<int>(file)];
}

Callbacks::displayTest_t Callbacks::getCallback(DisplayTest test)
{
    Callbacks::displayTest_t callbacks[] = {
        [](TestCase const* test){
            if (test->m_result == Result::Passed)
                return;
            
            getCallback(DisplayTest::All)(test);
        },
        [](TestCase const* test){
            if (!test->m_bundle->m_displayed && !test->isFirstBundle())
                std::cout << '\n';
            
            test->display();
        }
    };

    return callbacks[static_cast<int>(test)];
}

