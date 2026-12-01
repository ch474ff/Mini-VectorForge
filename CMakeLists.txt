
cmake_minimum_required(VERSION 3.16)

project(MiniVectorForge
    VERSION 1.0
    LANGUAGES CXX
)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable testing
enable_testing()

# Include directory
include_directories(${PROJECT_SOURCE_DIR}/include)

# Core source files
set(CORE_SOURCES
    src/vector_store.cpp
    src/distance_metric.cpp
    src/search.cpp
    src/event_logger.cpp
    src/vector_forge.cpp
)

# Build reusable core library
add_library(vectorforge_core STATIC ${CORE_SOURCES})

target_include_directories(vectorforge_core
    PUBLIC ${PROJECT_SOURCE_DIR}/include
)

# Compiler warnings
if(MSVC)
    target_compile_options(vectorforge_core PRIVATE /W4)
else()
    target_compile_options(vectorforge_core PRIVATE
        -Wall -Wextra -pedantic
    )
endif()

# Build CLI application
add_executable(vectorforge
    src/main.cpp
)

target_link_libraries(vectorforge
    PRIVATE vectorforge_core
)

# Test helper function

function(add_vectorforge_test test_name test_source)

    add_executable(${test_name}
        ${test_source}
    )

    target_link_libraries(${test_name}
        PRIVATE vectorforge_core
    )

    add_test(
        NAME ${test_name}
        COMMAND ${test_name}
    )

    # Run tests from the project root so relative paths work.
    set_tests_properties(${test_name} PROPERTIES
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    )

endfunction()


# Register all seven tests
add_vectorforge_test(
    test_vector_store
    tests/test_vector_store.cpp
)

add_vectorforge_test(
    test_distance_metric
    tests/test_distance_metric.cpp
)

add_vectorforge_test(
    test_search
    tests/test_search.cpp
)

add_vectorforge_test(
    test_event_logger
    tests/test_event_logger.cpp
)

add_vectorforge_test(
    test_vector_forge
    tests/test_vector_forge.cpp
)

add_vectorforge_test(
    test_recovery
    tests/test_recovery.cpp
)

add_vectorforge_test(
    test_search_observer
    tests/test_search_observer.cpp
)
