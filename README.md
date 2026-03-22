# R-Type Game Project

## Purpose

The aim of this "RType" project is to develop a "Horizontal Shmup" type game with cooperative multiplayer features,
supporting up to 4 players simultaneously.

This game is divided into two main parts, both of which are to be developed using the C++ programming language.
The game should be self-compiling with CMake, automatically installing all its dependencies.

The first part concerns the Game Server. It is through this server that players will receive the necessary information
for the graphical display. For example, it will notify players about the appearance of monsters.

The second and final part relates to the client side, encompassing everything to do with graphics and the display of
information received from the server. Thus, this part handles direct interactions with the user.

## Dependencies and Supported Platforms

None dependencies are required, all dependencies are built during the cmake process.
There is the used dependencies :
- SFML (Graphical lib to display the game to the user)
- Asio (For all the Server/Client Interactions through network)

The project is multiplatform and can be run on Linux and Windows system.

# Build Project

## Generate Binary

### CMake Build

To build project with CMake, enter this command at the root :
cmake -B build/

It is possible to specify which binary to build or not :
cmake -DBUILD_SERVER=OFF -DBUILD_CLIENT=ON -B build/

### Build The Binary From Makefile

make -C build/

From this command binaries will be created in the bin/ directory :
- r-type_client
- r-type_server

### Clean The Binary

If you want to clean the project:
make clean -C build/

## How to Use

### Server

To launch the server with default port (54000)
./bin/r-type_server

Or you can specify the port, for example 12000 :
./bin/r-type_server 12000

### Client

To launch the client which will connect to the server:
./bin/r-type_client

# Authors

- Maxence Canler (Server Part)
- Crestien Alexandre (Graphical Part)
- François Legry (Graphical Part)
- Valentin Gallerand (Server Part)
- Victor Braun (Graphical Part)

# Useful Links/Reference

Developper Documentation ->

Protocol Documentation ->
