#include "include/Server.hpp"

void Server::messageListener() {
    std::cout << "Start listenning for informations..." << std::endl;

    while (this->isRunning) {
        sf::Packet packet;
        sf::IpAddress sender;
        unsigned short senderPort;

        if (this->socket.receive(packet, sender, senderPort) ==
            sf::Socket::Done) {
            std::lock_guard<std::mutex> lock(this->packetMutex);
            this->handlePacket(packet, sender, senderPort);
        }
    }
}

void Server::notifyPlayers(sf::Packet packet) {
    std::lock_guard<std::mutex> lock(this->clientsMutex);

    for (const auto &client : clients) {
        if (socket.send(packet, client.first, client.second) !=
            sf::Socket::Done) {
            std::cerr << "Failed to send message to player at " << client.first
                      << std::endl;
        }
    }
}

void Server::notifyPlayersExcept(sf::Packet packet, const sf::IpAddress &sender,
                                 unsigned short senderPort) {
    std::lock_guard<std::mutex> lock(this->clientsMutex);

    for (const auto &client : clients) {
        if (!(client.first == sender && client.second == senderPort)) {
            if (socket.send(packet, client.first, client.second) !=
                sf::Socket::Done) {
                std::cerr << "Failed to send message to player at "
                          << client.first << std::endl;
            }
        }
    }
}