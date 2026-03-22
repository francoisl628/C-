#include "../include/UDPClient.hpp"
#include <sstream>

void UDPClient::processReceivedPacket(sf::Packet &packet) {
    std::string messageType;
    if (!(packet >> messageType)) {
        std::cerr << "Failed to extract message type from packet." << std::endl;
        return;
    } 

    if (messageType == "Initialization Acknowledgement")
        this->handleConnectionResponse(packet);
    if (messageType == "NewHost")
        this->becomeHost();
    if (messageType == "Player")
        this->handlePlayerPacket(packet);
    if (messageType == "Flash")
        this->handleFlashPacket(packet);
    if (messageType == "Missile")
        this->handleMissilePacket(packet);
    if (messageType == "Enemy")
        this->handleEnemyPacket(packet);
    if (messageType == "Asteroid")
        this->handleAsteroidPacket(packet);
    if (messageType == "SmallAsteroid")
        this->handleSmallAsteroidPacket(packet);
    if (messageType == "Update:Player")
        this->handleUpdatePlayer(packet);
    if (messageType == "Update:Missile")
        this->handleUpdateMissile(packet);
    if (messageType == "Update:Enemy")
        this->handleUpdateEnemy(packet);
}

sf::Packet UDPClient::createConnectionPacket() {
    sf::Packet packet;
    packet << "InitializationRequest" << this->generateClientID();
    return packet;
}

sf::Packet UDPClient::createDisconnectionPacket() {
    sf::Packet packet;
    packet << "Disconnection";
    return packet;
}

sf::Packet UDPClient::createPlayerPacket(float x, float y, std::uint32_t id) {
    sf::Packet playerProtocolPacket;
    playerProtocolPacket << "Player" << x << y << id;
    return playerProtocolPacket;
}

sf::Packet UDPClient::createFlashPacket(float x, float y, std::uint32_t id) {
    sf::Packet playerProtocolPacket;
    playerProtocolPacket << "Flash" << x << y << id;
    return playerProtocolPacket;
}

sf::Packet UDPClient::createMissilePacket(float x, float y, std::uint32_t id) {
    sf::Packet missileProtocolPacket;
    missileProtocolPacket << "Missile" << x << y << id;
    return missileProtocolPacket;
}

sf::Packet UDPClient::createEnemyPacket(float x, float y, std::uint32_t id) {
    if (!this->isHost) {
        std::cerr << "You need to be host to create an enemy packet."
                  << std::endl;
        sf::Packet errorPacket;
        errorPacket << "Error: client is not host";
        return errorPacket;
    }

    sf::Packet enemyProtocolPacket;
    enemyProtocolPacket << "Enemy" << x << y << id;
    return enemyProtocolPacket;
}

sf::Packet UDPClient::createAsteroidPacket(float x, float y, float dx, float dy, std::uint32_t id) {
    if (!this->isHost) {
        std::cerr << "You need to be host to create an enemy packet."
                  << std::endl;
        sf::Packet errorPacket;
        errorPacket << "Error: client is not host";
        return errorPacket;
    }

    sf::Packet enemyProtocolPacket;
    enemyProtocolPacket << "Asteroid" << x << y << dx << dy << id;
    return enemyProtocolPacket;
}

sf::Packet UDPClient::createSmallAsteroidPacket(float x, float y, float dx, float dy, std::uint32_t id) {
    if (!this->isHost) {
        std::cerr << "You need to be host to create an enemy packet."
                  << std::endl;
        sf::Packet errorPacket;
        errorPacket << "Error: client is not host";
        return errorPacket;
    }

    sf::Packet enemyProtocolPacket;
    enemyProtocolPacket << "SmallAsteroid" << x << y << dx << dy << id;
    return enemyProtocolPacket;
}

sf::Packet UDPClient::updatePlayerPacket(float x, float y, std::uint32_t id) {
    sf::Packet playerProtocolPacket;
    playerProtocolPacket << "Update:Player" << x << y << id;
    return playerProtocolPacket;
}

sf::Packet UDPClient::updateMissilePacket(float x, float y, std::uint32_t id) {
    sf::Packet missileProtocolPacket;
    missileProtocolPacket << "Update:Missile" << x << y << id;
    return missileProtocolPacket;
}

sf::Packet UDPClient::updateEnemyPacket(float x, float y, std::uint32_t id) {
    sf::Packet enemyProtocolPacket;
    enemyProtocolPacket << "Update:Enemy" << x << y << id;
    return enemyProtocolPacket;
}
sf::Packet UDPClient::updateAsteroidPacket(float x, float y, float dx, float dy, std::uint32_t id) {
    sf::Packet enemyProtocolPacket;
    enemyProtocolPacket << "Update:Asteroid" << x << y << dx << dy << id;
    return enemyProtocolPacket;
}