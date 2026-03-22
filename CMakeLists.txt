    cmake_minimum_required(VERSION "3.14.6")

project("r-type")
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Assurez-vous que la version de CMake est compatible avec celle requise par SFML
if(${CMAKE_VERSION} VERSION_LESS "3.5")
    message(FATAL_ERROR "CMake version 3.5 or higher is required")
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

option(BUILD_SERVER "Build the server binary" ON)
option(BUILD_CLIENT "Build the client binary" ON)

# Inclure FetchContent pour SFML

if(CMAKE_BUILD_TYPE MATCHES Debug)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g")
endif()

if(BUILD_SERVER)
    add_subdirectory(src/RTypeServer)
endif()

if(BUILD_CLIENT)
    add_subdirectory(src/RTypeClient)

endif()

if(WIN32)
    # Exemple : Définir les drapeaux MSVC
    # set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4")
endif()
