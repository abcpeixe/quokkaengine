cmake_minimum_required(VERSION 3.20)
project(quokkaengine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

include(FetchContent)

option(EDITOR "Will compile the editor executable" OFF)

if(EDITOR)
  fetchcontent_declare(
  imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG docking
  GIT_SHALLOW TRUE
)

  fetchcontent_declare(
  rlimgui
  GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git
  GIT_TAG main
  GIT_SHALLOW TRUE
)

  fetchcontent_declare(
  nfd
  GIT_REPOSITORY https://github.com/btzy/nativefiledialog-extended.git
  GIT_TAG master
  GIT_SHALLOW TRUE
  GIT_SUBMODULES_RECURSE TRUE
  )
endif()

fetchcontent_declare(
  json
  URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

fetchcontent_declare(
  raylib
  URL https://github.com/raysan5/raylib/archive/refs/tags/6.0.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

fetchcontent_declare(
  SDL3
  GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
  GIT_TAG release-3.2.18
  GIT_SHALLOW TRUE
)

if(EDITOR)
  fetchcontent_makeavailable(imgui rlimgui nfd)
endif()

fetchcontent_makeavailable(json raylib SDL3)

if(EDITOR)
  file(GLOB IMGUI_SOURCES CONFIGURE_DEPENDS ${imgui_SOURCE_DIR}/*.cpp)

  add_library(rlimgui_lib STATIC
${IMGUI_SOURCES}
${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp
${rlimgui_SOURCE_DIR}/rlImGui.cpp
)

  target_include_directories(rlimgui_lib PUBLIC
${imgui_SOURCE_DIR}
${rlimgui_SOURCE_DIR}
${CMAKE_CURRENT_SOURCE_DIR}/src
)

  target_link_libraries(rlimgui_lib PUBLIC raylib)

endif()

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

if(NOT EDITOR)
  list(FILTER SOURCES EXCLUDE REGEX "/editor/")
  list(FILTER SOURCES EXCLUDE REGEX "/main\\.cpp$")
endif()

if(EDITOR)
  add_executable(${PROJECT_NAME} ${SOURCES})
endif()

if(NOT EDITOR)
  add_library(${PROJECT_NAME} STATIC ${SOURCES})
  target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
endif()

if(EDITOR)

  target_link_libraries(${PROJECT_NAME} PRIVATE
rlimgui_lib
nfd
)

endif()

target_link_libraries(${PROJECT_NAME} PRIVATE
raylib
nlohmann_json::nlohmann_json
SDL3::SDL3
)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UBSan" OFF)

if(ENABLE_SANITIZERS)
  if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
            -g
        )

    target_link_options(${PROJECT_NAME} PRIVATE
            -fsanitize=address,undefined
        )
  endif()
endif()
