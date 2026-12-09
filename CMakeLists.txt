cmake_minimum_required(VERSION 3.25)
project(fineng_mc)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(main cpp/main.cpp
        cpp/WebSocket.h
        cpp/WebSocket.cpp
        cpp/DeribitFeed.h
        cpp/DeribitFeed.cpp)
target_link_libraries(main ws2_32)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
        WebSocket_test
        tests/WebSocketTest.cpp
        cpp/WebSocket.cpp
)
target_include_directories(WebSocket_test PRIVATE cpp)
target_link_libraries(
        WebSocket_test
        GTest::gtest_main
        ws2_32
)

include(GoogleTest)
gtest_discover_tests(WebSocket_test)
