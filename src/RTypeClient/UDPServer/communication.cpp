#include "../include/UDPClient.hpp"

void UDPClient::listenForUpdates() {
    while (this->isRunning) {
        sf::Packet packet;
        sf::IpAddress sender;
        unsigned short senderPort;
        if (socket.receive(packet, sender, senderPort) == sf::Socket::Done) {
            this->processReceivedPacket(packet);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

bool UDPClient::send(sf::Packet &packet) {
    float x, y;
    std::uint32_t id;
    std::string messageType;
    packet >> messageType >> x >> y >> id;
    if (socket.send(packet, address, port) != sf::Socket::Done) {
        std::cerr << "Failed to send packet to client." << std::endl;
        return false;
    }
    return true;
}

std::string UDPClient::generateClientID() {
    auto now = std::chrono::system_clock::now();
    auto duration = now.time_since_epoch();
    auto millis =
        std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();

    return std::to_string(millis);
}

bool UDPClient::connectToServer() {
    sf::Packet connectionPacket = this->createConnectionPacket();
    return this->send(connectionPacket);
}

void UDPClient::disconnectFromServer() {
    sf::Packet disconnectionPacket = this->createDisconnectionPacket();
    this->send(disconnectionPacket);
}