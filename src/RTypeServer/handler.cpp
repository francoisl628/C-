#include "include/Server.hpp"

void Server::handlePacket(sf::Packet packet, const sf::IpAddress &sender,
                          unsigned short senderPort) {
    std::string messageType;
    packet >> messageType;

    this->handleMessageType(messageType, packet, sender, senderPort);
}

void Server::handleMessageType(const std::string &messageType,
                               sf::Packet &packet, const sf::IpAddress &sender,
                               unsigned short senderPort) {
                            
    if (messageType == CONNECTION)
        this->handleConnectionRequest(sender, senderPort, packet);
    if (messageType == DISCONNECTION)
        this->handleDisconnection(sender, senderPort);
    if (messageType == PLAYER)
        this->handlePlayerPacket(sender, senderPort, packet);
    if (messageType == "Flash")
        this->handleFlashPacket(sender, senderPort, packet);
    if (messageType == MISSILE)
        this->handleMissilePacket(sender, senderPort, packet);
    if (messageType == ENEMY)
        this->handleEnemyPacket(sender, senderPort, packet);
    if (messageType == "Asteroid")
        this->handleAsteroidPacket(sender, senderPort, packet);
    if (messageType == "SmallAsteroid")
        this->handleSmallAsteroidPacket(sender, senderPort, packet);
    if (messageType == "Update:Player")
        this->handleUpdatePlayerPacket(sender, senderPort, packet);
    if (messageType == "Update:Missile")
        this->handleUpdateMissilePacket(sender, senderPort, packet);
    if (messageType == "Update:Enemy")
        this->handleUpdateEnemyPacket(sender, senderPort, packet);
    if (messageType == "Update:Player")
        this->handleUpdatePlayerPacket(sender, senderPort, packet);
    
}

void Server::handleDisconnection(const sf::IpAddress &sender,
                                 unsigned short senderPort) {
    std::lock_guard<std::mutex> lock(this->clientsMutex);

    auto it = std::find_if(clients.begin(), clients.end(),
                           [&sender, &senderPort](const auto &client) {
                               return client.first == sender &&
                                      client.second == senderPort;
                           });

    bool wasHost = (it == clients.begin());
    if (it != clients.end()) {
        clients.erase(it);
    }

    if (wasHost && !clients.empty()) {
        auto &newHost = clients.front();
        sf::Packet hostPacket;
        hostPacket << NEW_HOST;
        socket.send(hostPacket, newHost.first, newHost.second);
    }
}

void Server::handleConnectionRequest(const sf::IpAddress &sender,
                                     unsigned short senderPort,
                                     sf::Packet packet) {
    std::lock_guard<std::mutex> lock(this->clientsMutex);

    std::string clientID;
    if (!(packet >> clientID)) {
        std::cerr << "Error extracting clientID from packet." << std::endl;
        return;
    }

    std::string sessionID = generateSessionID();
    bool isHost = clients.empty();
    sf::Packet responsePacket;

    if (clients.size() >= MAX_PLAYERS) {
        std::cout << "Connection attempt failed: server is full." << std::endl;
        responsePacket << "Initialization Acknowledgement" << sessionID
                       << "Failure: Server Full";
    } else {
        auto it = std::find_if(clients.begin(), clients.end(),
                               [&sender, &senderPort](const auto &client) {
                                   return client.first == sender &&
                                          client.second == senderPort;
                               });

        if (it == clients.end()) {
            clients.emplace_back(sender, senderPort);
            std::cout << "New client connected: " << sender << ":" << senderPort
                      << std::endl;
            responsePacket << "Initialization Acknowledgement" << sessionID
                           << (isHost ? "SuccessHost" : "Success");
        } else {
            responsePacket << "Initialization Acknowledgement" << sessionID
                           << "Failure: Already Connected";
        }
    }
    socket.send(responsePacket, sender, senderPort);
}

void Server::handlePlayerPacket(const sf::IpAddress &sender,
                                unsigned short senderPort, sf::Packet packet) {
    sf::Packet newPacket;
    std::string messageType = PLAYER;
    float x, y;
    std::uint32_t id;
    packet >> x >> y >> id;
    newPacket << messageType << x << y << id;

    notifyPlayersExcept(newPacket, sender, senderPort);
}

void Server::handleMissilePacket(const sf::IpAddress &sender,
                                 unsigned short senderPort, sf::Packet packet) {
    sf::Packet newPacket;
    std::string messageType = MISSILE;
    float x, y;
    std::uint32_t id;
    packet >> x >> y >> id;
    newPacket << messageType << x << y << id;

    notifyPlayersExcept(newPacket, sender, senderPort);
}

void Server::handleEnemyPacket(const sf::IpAddress &sender,
                               unsigned short senderPort, sf::Packet packet) {
    sf::Packet newPacket;
    std::string messageType = ENEMY;
    float x, y;
    std::uint32_t id;
    packet >> x >> y >> id;
    newPacket << messageType << x << y << id;

    notifyPlayersExcept(newPacket, sender, senderPort);
}

void Server::handleUpdatePlayerPacket(const sf::IpAddress &sender,
                                unsigned short senderPort, sf::Packet packet) {
    sf::Packet newPacket;
    std::string messageType = "Update:Player";
    float x, y;
    std::uint32_t id;
    packet >> x >> y >> id;
    newPacket << messageType << x << y << id;

    notifyPlayersExcept(newPacket, sender, senderPort);
}

void Server::handleFlashPacket(const sf::IpAddress &sender,
                                unsigned short senderPort, sf::Packet packet) {
    sf::Packet newPacket;
    std::string messageType = "Flash";
    float x, y;
    std::uint32_t id;
    packet >> x >> y >> id;
    newPacket << messageType << x << y << id;

    notifyPlayersExcept(newPacket, sender, senderPort);
}

void Server::handleAsteroidPacket(const sf::IpAddress &sender,
                                unsigned short senderPort, sf::Packet packet) {
    sf::Packet newPacket;
    std::string messageType = "Asteroid";
    float x, y, dx, dy;
    std::uint32_t id;
    packet >> x >> y >> dx >> dy >> id;
    newPacket << messageType << x << y << dx << dy << id;

    notifyPlayersExcept(newPacket, sender, senderPort);
}

void Server::handleSmallAsteroidPacket(const sf::IpAddress &sender,
                                unsigned short senderPort, sf::Packet packet) {
    sf::Packet newPacket;
    std::string messageType = "SmallAsteroid";
    float x, y, dx, dy;
    std::uint32_t id;
    packet >> x >> y >> dx >> dy >> id;
    newPacket << messageType << x << y << dx << dy << id;

    notifyPlayersExcept(newPacket, sender, senderPort);
}

void Server::handleUpdateMissilePacket(const sf::IpAddress &sender,
                                unsigned short senderPort, sf::Packet packet) {
    sf::Packet newPacket;
    std::string messageType = "Update:Missile";
    float x, y;
    std::uint32_t id;
    packet >> x >> y >> id;
    newPacket << messageType << x << y << id;

    notifyPlayersExcept(newPacket, sender, senderPort);
}

void Server::handleUpdateEnemyPacket(const sf::IpAddress &sender,
                                unsigned short senderPort, sf::Packet packet) {
    sf::Packet newPacket;
    std::string messageType = "Update:Enemy";
    float x, y;
    std::uint32_t id;
    packet >> x >> y >> id;
    newPacket << messageType << x << y << id;

    notifyPlayersExcept(newPacket, sender, senderPort);
}

void Server::handleUpdateAsteroidPacket(const sf::IpAddress &sender,
                                unsigned short senderPort, sf::Packet packet) {
    sf::Packet newPacket;
    std::string messageType = "Update:Asteroid";
    float x, y;
    std::uint32_t id;
    packet >> x >> y >> id;
    newPacket << messageType << x << y << id;

    notifyPlayersExcept(newPacket, sender, senderPort);
}