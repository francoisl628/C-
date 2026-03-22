# Source file for server binary
set(SERVER_SOURCES main.cpp server.cpp communication.cpp handler.cpp session.cpp)

include(FetchContent)

FetchContent_Declare(
    sfml
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.x
)

FetchContent_MakeAvailable(sfml)

# create executable from the sources
add_executable("r-type_server" ${SERVER_SOURCES})

target_link_libraries("r-type_server" PRIVATE sfml-graphics sfml-audio sfml-network sfml-window sfml-system)

# Windows-specific configurations
if (WIN32)
    # Example: Link with Windows-specific libraries or set options
endif ()
