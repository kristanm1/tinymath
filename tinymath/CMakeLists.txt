add_library(tinymath INTERFACE)

target_compile_features(tinymath
    INTERFACE
        cxx_std_17)

target_include_directories(tinymath
    INTERFACE
        include)
