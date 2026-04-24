cmake_minimum_required(VERSION 3.16)

project(NeuroSort VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(EXISTS "/opt/homebrew/opt/sfml/lib/cmake/SFML/SFMLConfig.cmake")
    list(PREPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/sfml/lib/cmake")
endif()

find_package(SFML 3 CONFIG REQUIRED COMPONENTS Graphics Window System)

add_executable(NeuroSort
    main.cpp
    AnimatedSorter.cpp
    DataLoader.cpp
    HUD.cpp
    Visualizer.cpp
)

target_include_directories(NeuroSort PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(NeuroSort PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)

add_custom_command(TARGET NeuroSort POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/data.csv"
            "$<TARGET_FILE_DIR:NeuroSort>/data.csv"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/sansation.ttf"
            "$<TARGET_FILE_DIR:NeuroSort>/sansation.ttf"
    VERBATIM
)