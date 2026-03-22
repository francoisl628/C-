#include "include/Server.hpp"

Server::Server(unsigned short port) {
    this->port = port;
    this->isRunning = true;
    std::cout << "Configuring server..." << std::endl;
    this->configureServer();
    std::cout << "Configuring finish. Starting server on port " << this->port
              << std::endl;
    messageReceiverThread = std::thread(&Server::messageListener, this);
    this->run();
}

Server::~Server() {
    this->stop();
    if (messageReceiverThread.joinable()) {
        messageReceiverThread.join();
    }
}

void Server::configureServer() {
    this->socket.setBlocking(false);
    if (this->socket.bind(this->port) != sf::Socket::Done) {
        std::cerr << "Could not bind to port " << this->port << std::endl;
        exit(84);
    }
}

void Server::run() {
    sf::Clock clock;
    sf::Time lastUpdateSent = sf::Time::Zero;

    while (this->isRunning) {
        sf::Time elapsed = clock.getElapsedTime();

        if (elapsed - lastUpdateSent > sf::milliseconds(5000)) {
            lastUpdateSent = elapsed;
            // this->notifyPlayers();
        }

        sf::sleep(sf::microseconds(10));
    }
}

void Server::stop() {
    this->isRunning = false;
    this->socket.unbind();
    std::cout << "Server stopped." << std::endl;
}