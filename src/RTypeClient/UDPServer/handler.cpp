#include "../include/UDPClient.hpp"

void UDPClient::handlePlayerPacket(sf::Packet packet) {
    float x, y;
    std::uint32_t id;

    if (packet >> x >> y >> id) {
        listener->onEntityCreatedPlayer(x, y, id);
    } else {
        std::cerr << "Erreur lors de l'extraction des données du packet.: handlePlayerpacket" << std::endl;
    }
    
}

void UDPClient::handleFlashPacket(sf::Packet packet) {
    float x, y;
    std::uint32_t id;

    if (packet >> x >> y >> id) {
        listener->onEntityCreatedFlash(x, y, id);
    } else {
        std::cerr << "Erreur lors de l'extraction des données du packet: handleFlashpacket." << std::endl;
    }
}

void UDPClient::handleMissilePacket(sf::Packet packet) {
    float x, y;
    std::uint32_t id;

    if (packet >> x >> y >> id) {
        listener->onEntityCreatedMissile(x, y, id);
    } else {
        std::cerr << "Erreur lors de l'extraction des données du packet: handleMissilepacket." << std::endl;
    }
}

void UDPClient::handleEnemyPacket(sf::Packet packet) {
    float x, y;
    std::uint32_t id;

    if (packet >> x >> y >> id) {
        listener->onEntityCreatedEnemy(x, y, id);
    } else {
        std::cerr << "Erreur lors de l'extraction des données du packet." << std::endl;
    }
}

void UDPClient::handleAsteroidPacket(sf::Packet packet) {
    float x, y, dx, dy;
    std::uint32_t id;

    if (packet >> x >> y >> dx >> dy >> id) {
        listener->onEntityCreatedAsteroid(x, y, dx, dy, id);
    } else {
        std::cerr << "Erreur lors de l'extraction des données du packet." << std::endl;
    }
}

void UDPClient::handleSmallAsteroidPacket(sf::Packet packet) {
    float x, y, dx, dy;
    std::uint32_t id;

    if (packet >> x >> y >> dx >> dy >> id) {
        listener->onEntityCreatedSmallAsteroid(x, y, dx, dy, id);
    } else {
        std::cerr << "Erreur lors de l'extraction des données du packet." << std::endl;
    }
}

void UDPClient::handleConnectionResponse(sf::Packet &packet) {
    std::string sessionID, status;
    packet >> sessionID >> status;

    if (status == "SuccessHost") {
        this->isHost = true;
        std::cout << "Connected as host." << std::endl;
    } else {
        std::cout << "Connected as client." << std::endl;
    }
}

void UDPClient::handleUpdatePlayer(sf::Packet packet) {
    float x, y;
    std::uint32_t id;

    if (packet >> x >> y >> id) {
        listener->onEntityUpdatedPlayer(x, y, id);
    } else {
        std::cerr << "Erreur lors de l'extraction des données du packet." << std::endl;
    }

}

void UDPClient::handleUpdateMissile(sf::Packet packet) {
    float x, y;
    std::uint32_t id;

    if (packet >> x >> y >> id) {
        listener->onEntityUpdated(x, y, id);
    } else {
        std::cerr << "Erreur lors de l'extraction des données du packet. handle" << std::endl;
    }
}

void UDPClient::handleUpdateEnemy(sf::Packet packet) {
    float x, y;
    std::uint32_t id;

    if (packet >> x >> y >> id) {
        listener->onEntityUpdated(x, y, id);
    } else {
        std::cerr << "Erreur lors de l'extraction des données du packet." << std::endl;
    }
}

void UDPClient::handleUpdateAsteroid(sf::Packet packet) {
    float x, y;
    std::uint32_t id;

    if (packet >> x >> y >> id) {
        listener->onEntityUpdated(x, y, id);
    } else {
        std::cerr << "Erreur lors de l'extraction des données du packet." << std::endl;
    }
}