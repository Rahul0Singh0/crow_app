# Crow C++ Framework Setup on Windows 11 (Successful Guide)

This document explains **step-by-step how to successfully set up and run
a Crow C++ web server on Windows 11** using **VS Code, CMake, vcpkg, and
MSVC**.

------------------------------------------------------------------------

## ✅ Final Working Stack

-   VS Code (Editor)
-   Visual Studio Build Tools (MSVC Compiler)
-   CMake 4.x
-   vcpkg (Dependency Manager)
-   Crow (Header-only framework)
-   Asio (Standalone)
-   Boost
-   OpenSSL

------------------------------------------------------------------------
## 🔧 CMake 4.x

**CMake** is a cross-platform build system generator used to manage and
automate the build process of C++ projects.

-   CMake does not compile code directly
-   It generates platform-specific build files (e.g., Visual Studio
    solutions on Windows)
-   CMake 4.x removes legacy modules (like `FindBoost`) and enforces
    modern **CONFIG-based package discovery**

**Why used in this project?** - Manages project structure and builds -
Integrates smoothly with vcpkg - Works reliably with MSVC on Windows

**Interview Point:**\
CMake is used to configure, build, and manage C++ projects in a portable
and scalable way.

------------------------------------------------------------------------

## 📦 vcpkg (Dependency Manager)

**vcpkg** is a C++ package manager developed by Microsoft.

-   Installs and manages third-party C++ libraries
-   Builds libraries using the same compiler as the project
-   Integrates automatically with CMake and Visual Studio

**Why used in this project?** - Manages Boost, OpenSSL, and Asio
dependencies - Avoids manual include and library path configuration -
Ensures consistent builds across systems

**Interview Point:**\
vcpkg simplifies C++ dependency management by providing
compiler-compatible libraries.

------------------------------------------------------------------------

## 🐦 Crow (Header-Only Framework)

**Crow** is a lightweight, high-performance C++ web framework inspired
by Flask.

-   Used to build HTTP servers and REST APIs
-   Header-only (no separate build required)
-   Built on top of Asio

**Key Features:** - URL routing using `CROW_ROUTE` - JSON request and
response handling - Middleware support - Multithreaded server support

**Why used in this project?** - Simple syntax for backend development in
C++ - High performance and low latency

**Interview Point:**\
Crow is a fast, header-only C++ web framework used to build RESTful
APIs.

------------------------------------------------------------------------

## ⚡ Asio (Standalone)

**Asio** is a C++ library for asynchronous input/output operations.

-   Handles networking, sockets, timers, and concurrency
-   Can be used independently (standalone) or with Boost
-   Crow internally uses Asio for HTTP networking

**Why standalone Asio?** - Lightweight and faster builds - No dependency
on Boost.Asio

**Interview Point:**\
Asio provides asynchronous networking and event handling for
high-performance servers.

------------------------------------------------------------------------

## 🧩 Boost

**Boost** is a collection of high-quality, peer-reviewed C++ libraries.

-   Extends the C++ Standard Library
-   Many Boost libraries later become part of standard C++
-   Crow uses some Boost utilities internally

**Common Boost Modules:** - boost::system - boost::thread -
boost::utility

**Why used in this project?** - Required by Crow for internal
functionality - Installed via vcpkg using modern CMake configuration

**Interview Point:**\
Boost provides reusable C++ libraries that support advanced systems
programming.

------------------------------------------------------------------------

## 🔐 OpenSSL

**OpenSSL** is an open-source cryptography and SSL/TLS library.

-   Enables HTTPS support
-   Provides encryption, hashing, and certificate handling
-   Used for secure communication in web applications

**Why used in this project?** - Allows Crow to support HTTPS - Required
for secure data transmission

**Interview Point:**\
OpenSSL provides encryption and SSL/TLS support for secure web
communication.

------------------------------------------------------------------------

## 🧠 Stack Summary

This project uses: - **CMake** for build configuration\
- **vcpkg** for dependency management\
- **Crow** as the C++ web framework\
- **Asio** for asynchronous networking\
- **Boost** for utility libraries\
- **OpenSSL** for secure communication

------------------------------------------------------------------------

## 1. Install Required Tools

### 1.1 Visual Studio Build Tools

Install **Visual Studio 2022 Build Tools** and select: - MSVC v143 -
Windows 10/11 SDK - CMake tools for Windows

> Visual Studio IDE is NOT required.

------------------------------------------------------------------------

### 1.2 Install CMake

Download from: https://cmake.org/download/

Verify:

``` bash
cmake --version
```

------------------------------------------------------------------------

### 1.3 Install Git

Download from: https://git-scm.com/

Verify:

``` bash
git --version
```

------------------------------------------------------------------------

## 2. Install vcpkg

### 2.1 Clone vcpkg

``` powershell
cd C:\
git clone https://github.com/microsoft/vcpkg.git
```

### 2.2 Bootstrap vcpkg

``` powershell
cd C:\vcpkg
.\bootstrap-vcpkg.bat
```

### 2.3 Install Dependencies

``` powershell
C:\vcpkg\vcpkg install boost openssl asio
```

------------------------------------------------------------------------

## 3. Install Crow Framework

Crow is **header-only**, so no build is required.
Installation directory is your project root directory.[or anywhere based on requirement]

``` powershell
cd D:\C++
git clone https://github.com/CrowCpp/Crow.git
```

Folder structure:

    Crow/
     └── include/
         ├── crow.h
         └── crow/

------------------------------------------------------------------------

## 4. Project Structure

    crow_app/
    ├── main.cpp
    ├── CMakeLists.txt
    ├── Crow/
    │   └── include/
    ├── controllers/
    ├── services/
    ├── routes/
    ├── models/
    ├── config/

------------------------------------------------------------------------

## 5. CMakeLists.txt (FINAL -- WORKING)

``` cmake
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
```

------------------------------------------------------------------------

## 6. Build the Project (PowerShell)

⚠️ Important: **Do not use `^` in PowerShell**

``` powershell
cd D:\C++\crow_app

cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build
```

------------------------------------------------------------------------

## 8. Run the Server

``` powershell
build\Debug\crow_api.exe
```

Open browser:

    http://localhost:18080

Output:

    Crow is working!

------------------------------------------------------------------------

## 9. Connect with mysql
Install MySQL Connector/C++ (vcpkg)
``` bash
C:\vcpkg\vcpkg install libmysql
```

Verify installed:
``` bash
C:\vcpkg\vcpkg install libmysql
```
#### Add MySQL library directory
target_link_directories(crow_api PRIVATE
    C:/vcpkg/installed/x64-windows/lib
)

#### Link libraries
target_link_libraries(crow_api
    Boost::boost
    OpenSSL::SSL
    OpenSSL::Crypto
    asio::asio
    libmysql
)

### Boost Not Found

✔ Use:

``` cmake
find_package(Boost CONFIG REQUIRED)
```

### asio.hpp Not Found

✔ Install Asio:

``` powershell
vcpkg install asio
```

### CMake Toolchain Error

✔ Use **single-line command** in PowerShell

------------------------------------------------------------------------

## 10. Interview-Ready Points

-   Crow is a lightweight C++ web framework inspired by Flask
-   Uses Asio for asynchronous networking
-   vcpkg manages dependencies cleanly on Windows
-   CMake 4.x requires CONFIG-based packages

------------------------------------------------------------------------

## ✅ Final Status

✔ Crow server running successfully\
✔ All dependencies resolved\
✔ Windows 11 compatible\
✔ Production-grade setup

------------------------------------------------------------------------

Happy Coding 🚀
