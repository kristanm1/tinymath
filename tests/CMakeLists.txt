add_executable(tests)

add_subdirectory(deps/tinytest)

target_compile_options(tests
    PRIVATE
        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:Clang,GNU>>:-Wall;-Wextra;-Wpedantic;-Wconversion;-Wshadow>
        $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:MSVC>>:/W4>)

target_link_libraries(tests
    PRIVATE
        tinytestlib
        tinymath)

target_sources(tests
    PRIVATE
        src/test_common.cpp
        src/test_vector4.cpp
        src/test_matrix4.cpp
        src/test_quaternion.cpp
        src/main.cpp)

add_test(
    NAME tests
    COMMAND tests)
