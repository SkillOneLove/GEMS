add_executable(GEMS
    "GEMS.cpp"
    "GEMS.h"
)

target_compile_features(GEMS PRIVATE cxx_std_20)

target_link_libraries(GEMS PRIVATE SFML::Graphics)