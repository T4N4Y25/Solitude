cmake_minimum_required(VERSION 3.24)
project(GameEngine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Output executables to a bin folder in the root directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")

# ====================== Download and Build Dependencies ======================

include(FetchContent)

# raylib
find_package(raylib QUIET)
if (NOT raylib_FOUND)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

# doctest (modified doctest.h compatible with raylib)
find_package(doctest QUIET)
if (NOT doctest_FOUND)
    set(CMAKE_WARN_DEPRECATED OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        doctest
        GIT_REPOSITORY https://github.com/stephenlevitt/doctest-with-raylib.git
        GIT_TAG v1.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(doctest)
    set(CMAKE_WARN_DEPRECATED ON CACHE BOOL "" FORCE)
endif()

# =========================== Select Source Files for Compilation ============================

set(MAIN_CPP "main.cpp")
set(SRC_PATH "${CMAKE_SOURCE_DIR}/src")
set(TEST_PATH "${CMAKE_SOURCE_DIR}/tests")

file(GLOB ENGINE_SRC CONFIGURE_DEPENDS "${SRC_PATH}/*.cpp")
file(GLOB TEST_SRC_FILES CONFIGURE_DEPENDS "${TEST_PATH}/*.cpp")

set(TESTS_SRC ${ENGINE_SRC} ${TEST_SRC_FILES})
# Remove main.cpp from tests so doctest can use its own main() entry point
list(REMOVE_ITEM TESTS_SRC "${SRC_PATH}/${MAIN_CPP}")

# ==================================== Setup Targets =========================================

# Main executable target
set(ENGINE_EXE "GameEngine")
add_executable(${ENGINE_EXE} ${ENGINE_SRC})
target_include_directories(${ENGINE_EXE} PRIVATE ${SRC_PATH})

# Test executable target
set(TESTS_EXE "tests")
add_executable(${TESTS_EXE} ${TESTS_SRC})
target_include_directories(${TESTS_EXE} PRIVATE ${SRC_PATH})
target_include_directories(${TESTS_EXE} PRIVATE "${doctest_SOURCE_DIR}/doctest")

# ================================= Linker Settings ==========================================

if (WIN32)
    target_link_options(${ENGINE_EXE} PRIVATE -static)
    target_link_libraries(${ENGINE_EXE} PRIVATE raylib)
    target_link_options(${TESTS_EXE} PRIVATE -static)
    target_link_libraries(${TESTS_EXE} PRIVATE raylib)

elseif (UNIX AND NOT APPLE)
    target_link_options(${ENGINE_EXE} PRIVATE -static-libgcc -static-libstdc++)
    target_link_libraries(${ENGINE_EXE} PRIVATE raylib)
    target_link_options(${TESTS_EXE} PRIVATE -static-libgcc -static-libstdc++)
    target_link_libraries(${TESTS_EXE} PRIVATE raylib)

elseif (APPLE)
    target_include_directories(${ENGINE_EXE} PRIVATE ${raylib_SOURCE_DIR}/src)
    target_include_directories(${TESTS_EXE} PRIVATE ${raylib_SOURCE_DIR}/src)
    target_link_libraries(${ENGINE_EXE} PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
        raylib
    )
    target_link_libraries(${TESTS_EXE} PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
        raylib
    )
else()
    message(FATAL_ERROR "Unsupported platform: ${CMAKE_SYSTEM_NAME}.")
endif()

# ======================================== CTest ============================================

include(CTest)
enable_testing()
if (doctest_SOURCE_DIR)
    include(${doctest_SOURCE_DIR}/scripts/cmake/doctest.cmake)
endif()
doctest_discover_tests(${TESTS_EXE} WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})