cmake_minimum_required(VERSION 3.16)
project(BioSec_LAN_DHCP VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)
add_library(biosec_core
  core/ImmuneMemory.cpp core/CytokineDefense.cpp core/PhagocytosisEngine.cpp
  core/AdaptiveLearner.cpp core/BioSecDhcpEngine.cpp)
target_include_directories(biosec_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/core)
if(MSVC)
  target_compile_options(biosec_core PRIVATE /W4 /permissive-)
elseif(MINGW)
  target_compile_options(biosec_core PRIVATE -Wall -Wextra -Wpedantic)
  target_link_options(biosec_core PRIVATE -static-libgcc -static-libstdc++ -Wl,-Bstatic -lpthread -Wl,-Bdynamic)
else()
  target_compile_options(biosec_core PRIVATE -Wall -Wextra -Wpedantic)
endif()
add_executable(BioSec-LAN gui/main.cpp gui/MainWindow.cpp gui/MainWindow.hpp)
target_link_libraries(BioSec-LAN PRIVATE biosec_core Qt6::Widgets)
target_include_directories(BioSec-LAN PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/gui)
if(MINGW)
  target_link_options(BioSec-LAN PRIVATE -static-libgcc -static-libstdc++ -Wl,-Bstatic -lpthread -Wl,-Bdynamic)
endif()

# Ship the Qt libraries and platform plugins beside the executable so the
# built application can run on Windows machines without a Qt installation.
if(WIN32)
  find_program(WINDEPLOYQT_EXECUTABLE
    NAMES windeployqt
    HINTS "${Qt6_DIR}/../../../bin"
    REQUIRED)
  add_custom_command(TARGET BioSec-LAN POST_BUILD
    COMMAND "${WINDEPLOYQT_EXECUTABLE}" --compiler-runtime --no-translations
            "$<TARGET_FILE:BioSec-LAN>"
    COMMENT "Deploying Qt runtime next to BioSec-LAN.exe"
    VERBATIM)
endif()


include(CTest)
if(BUILD_TESTING)
  add_executable(biosec_core_scenarios tests/CoreScenarios.cpp)
  target_link_libraries(biosec_core_scenarios PRIVATE biosec_core)
  add_test(NAME biosec_core_scenarios COMMAND biosec_core_scenarios)
endif()
