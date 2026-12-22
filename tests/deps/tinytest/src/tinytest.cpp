#include "tinytest/tinytest.hpp"
#include "tinytest/bundle.hpp"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <iostream>

using namespace tinytest;

namespace
{

    char const* s_usage =
        "Usage: tinytest [options]\n"
        "Options:\n"
        "   --show-passed          Display passed test results\n"
        "   --show-absolute-path   Display absolute source file paths\n"
        "   --help                 Display this help message";

}

TinyTest& TinyTest::instance()
{
    static TinyTest instance{};
    return instance;
}

TinyTest::TinyTest()
    : m_processFileCallback(Callbacks::getCallback(Callbacks::ProcessFile::FileName))
    , m_displayTestCallback(Callbacks::getCallback(Callbacks::DisplayTest::FailAndEmpty))
{}

void TinyTest::parseArgs(int argc, char *argv[])
{
    for (int i = 1; i < argc; i++)
    {
        if (std::strcmp(argv[i], "--show-passed") == 0)
            m_options.m_showPass = true;
        else if (std::strcmp(argv[i], "--show-absolute-path") == 0)
            m_options.m_showAbsolutePath = true;
        else if (std::strcmp(argv[i], "--help") == 0)
            m_options.m_help = true;
        else
        {
            m_options.m_help = true;
            m_options.m_error = true;
            return;
        }
    }
}

void TinyTest::processArgs(TinyTest& instance)
{
    if (instance.m_options.m_showPass)
    {
        instance.m_displayTestCallback = Callbacks::getCallback(Callbacks::DisplayTest::All);
    }

    if (instance.m_options.m_showAbsolutePath)
    {
        instance.m_processFileCallback = Callbacks::getCallback(Callbacks::ProcessFile::AbsolutePath);
    }
}

int TinyTest::execute(int argc, char *argv[])
{
    auto& instance = TinyTest::instance();
    instance.parseArgs(argc, argv);
    if (instance.m_options.m_help)
    {
        std::cout << s_usage << std::endl;
        return instance.m_options.m_error ? EXIT_FAILURE : EXIT_SUCCESS;
    }

    instance.processArgs(instance);

    std::sort(instance.m_bundles.begin(), instance.m_bundles.end(),
        [](Bundle const* a, Bundle const* b){
            return std::strcmp(a->m_name, b->m_name) < 0;
        }
    );

    int result = EXIT_SUCCESS;
    for (std::size_t i = 0; i < instance.m_bundles.size(); i++)
    {
        auto bundle = instance.m_bundles[i];

        bundle->run(instance.m_displayTestCallback);
        bundle->display(i, i > 0 && instance.m_bundles[i - 1]->m_displayed, instance.m_processFileCallback);

        if (bundle->result() != Result::Passed)
            result = EXIT_FAILURE;
    }

    return result;
}

void TinyTest::registerBundle(Bundle& bundle)
{
    m_bundles.push_back(&bundle);
}
