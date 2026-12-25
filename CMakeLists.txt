cmake_minimum_required(VERSION 3.10)
project(BobrLauncher)

include(FetchContent)

set(CMAKE_EXPORT_COMPILE_COMMANDS On)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
  "${CMAKE_SOURCE_DIR}/bin/${CMAKE_SYSTEM_NAME}/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY
  "${CMAKE_SOURCE_DIR}/bin/${CMAKE_SYSTEM_NAME}/lib/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY
  "${CMAKE_SOURCE_DIR}/bin/${CMAKE_SYSTEM_NAME}/lib/")
set(CMAKE_SHARED_LIBRARY_PREFIX "")
set(CMAKE_STATIC_LIBRARY_PREFIX "")

# Libraries

FetchContent_Declare(
    webview
    GIT_REPOSITORY https://github.com/webview/webview
    GIT_TAG 0.12.0)
FetchContent_MakeAvailable(webview)

FetchContent_Declare(
  simdjson
  GIT_REPOSITORY https://github.com/simdjson/simdjson.git
  GIT_TAG        v5.4.1 # Check GitHub for the latest release tag
  GIT_SHALLOW    TRUE
)

FetchContent_Declare(
  cpr
  GIT_REPOSITORY https://github.com/libcpr/cpr.git
  GIT_TAG 1.15.1 # Use the desired release tag
)
FetchContent_MakeAvailable(cpr)

# Speedup building
set(SIMDJSON_JUST_LIBRARY ON CACHE INTERNAL "")
set(SIMDJSON_BUILD_STATIC ON CACHE INTERNAL "")

find_package(Boost REQUIRED CONFIG COMPONENTS filesystem)

file(GLOB_RECURSE LAUNCHER_SOURCES
  "${CMAKE_SOURCE_DIR}/src/launcher/*.cpp")
add_executable(BobrLauncher ${LAUNCHER_SOURCES})
target_include_directories(BobrLauncher
  PRIVATE "${CMAKE_SOURCE_DIR}/include/launcher/"
  PRIVATE "${CMAKE_SOURCE_DIR}/libs/nlohmann/include/"
)
target_link_libraries(BobrLauncher
  PRIVATE webview::core
  PRIVATE simdjson
  PRIVATE cpr::cpr
  PRIVATE Boost::boost
  PRIVATE Boost::filesystem
)

file(GLOB_RECURSE UPDATER_SOURCES
  "${CMAKE_SOURCE_DIR}/src/updater/*.cpp")
add_executable(Updater ${UPDATER_SOURCES})
target_include_directories(Updater
  PRIVATE "${CMAKE_SOURCE_DIR}/include/updater/"
)
target_link_libraries(Updater PRIVATE webview::core)

if(WIN32)
  target_link_libraries(${PROJECT_NAME} PRIVATE ws2_32)
elseif(UNIX)
  find_package(Threads REQUIRED)
  target_link_libraries(${PROJECT_NAME} PRIVATE Threads::Threads)
endif()
