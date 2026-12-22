add_library(tinytest STATIC)

target_compile_options(tinytest
    PRIVATE
        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:Clang,GNU>>:-Wall;-Wextra;-Wpedantic;-Wconversion;-Wshadow>
        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:MSVC>>:/W4>)

target_compile_features(tinytest
    PUBLIC
        cxx_std_11)

target_sources(tinytest
    PRIVATE
        src/bundle.cpp
        src/options.cpp
        src/tinytest.cpp
    
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            include
        FILES
            include/tinytest/bundle.hpp
            include/tinytest/options.hpp
            include/tinytest/tinytest.hpp)
