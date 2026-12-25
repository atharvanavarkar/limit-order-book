cmake_minimum_required(VERSION 3.14)
project(LimitOrderBook CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(SQLite3 REQUIRED)
find_package(Threads REQUIRED)

add_library(engine src/OrderBook.cpp)
target_include_directories(engine PUBLIC include)

add_executable(orderbook src/main.cpp)
target_link_libraries(orderbook engine)

add_executable(bench src/bench.cpp)
target_link_libraries(bench engine)

add_executable(server src/server.cpp)
target_link_libraries(server engine SQLite::SQLite3 Threads::Threads)
if(WIN32)
    target_compile_definitions(server PRIVATE _WIN32_WINNT=0x0A00)
    target_link_libraries(server ws2_32)
endif()

enable_testing()
add_executable(tests tests/test.cpp)
target_link_libraries(tests engine SQLite::SQLite3)
add_test(NAME tests COMMAND tests)
