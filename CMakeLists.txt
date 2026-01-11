cmake_minimum_required(VERSION 3.15)
project(crow_api)

set(CMAKE_CXX_STANDARD 17)
add_definitions(-D_WIN32_WINNT=0x0A00)

find_package(Boost CONFIG REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(asio CONFIG REQUIRED)

add_executable(crow_api
    main.cpp
    controllers/UserController.cpp
)

target_include_directories(crow_api PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Crow/include
    C:/vcpkg/installed/x64-windows/include
)

target_link_directories(crow_api PRIVATE
    C:/vcpkg/installed/x64-windows/lib
)

target_link_libraries(crow_api
    Boost::boost
    OpenSSL::SSL
    OpenSSL::Crypto
    asio::asio
    libmysql
)