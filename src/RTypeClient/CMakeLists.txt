file(GLOB UDPSERVER_SOURCES "UDPServer/*.cpp")

# Source file for client binary
set(CLIENT_SOURCES  main.cpp
                    ../ECSManager/ECSManager.cpp
                    ../ECSManager/Systems.cpp
                    tools.cpp
                    Game.cpp)


include(FetchContent)

FetchContent_Declare(
    sfml
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.x  # Ajustez cette version si nécessaire
)

FetchContent_MakeAvailable(sfml)

list(APPEND CLIENT_SOURCES ${UDPSERVER_SOURCES})
# create executable from the sources
add_executable("r-type_client" ${CLIENT_SOURCES})

target_link_libraries("r-type_client" PRIVATE sfml-graphics sfml-audio sfml-network sfml-window sfml-system)

# Windows-specific configurations
if (WIN32)
    # Example: Link with Windows-specific libraries or set options
endif ()
