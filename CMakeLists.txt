cmake_minimum_required(VERSION 3.20)
project(FlightSimEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS)
find_package(glm CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(Stb REQUIRED)  # stb_image.h - texture yukleme (header-only)
find_package(assimp CONFIG REQUIRED)  # FBX vb. model formatlari

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE ENGINE_HEADERS CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.h" "${CMAKE_SOURCE_DIR}/src/*.hpp")

add_executable(FlightSimEngine ${ENGINE_SOURCES} ${ENGINE_HEADERS})

target_include_directories(FlightSimEngine PRIVATE ${CMAKE_SOURCE_DIR}/src ${Stb_INCLUDE_DIR})

target_link_libraries(FlightSimEngine PRIVATE
    Boost::boost
    glm::glm
    glfw
    glad::glad
    assimp::assimp
)
