cmake_minimum_required(VERSION 3.10)
project(SessionPersistence)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_library(session_lib
    src/SessionContext.cpp
)

enable_testing()

find_package(GTest REQUIRED)

add_executable(test_session tests/test_session.cpp)

target_link_libraries(test_session
    session_lib
    GTest::gtest
    GTest::gtest_main
    pthread
)

add_test(NAME SessionTest COMMAND test_session)
