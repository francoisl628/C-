#ifndef SERVER_HPP
#define SERVER_HPP

#include "../../Data/Serializable.hpp"

#include <SFML/Network.hpp>
#include <array>
#include <atomic>
#include <functional>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <thread>
#include <vector>

#define CONNECTION "InitializationRequest"
#define DISCONNECTION "Disconnection"
#define PLAYER "Player"
#define MISSILE "Missile"
#define ENEMY "Enemy"
#define NEW_HOST "NewHost"
#define MAX_PLAYERS 4

class Server {
  public:
    /**
     * @brief Set the different variable, configure the server and then handle
     * in a different thread the message and the run loop.
     * @param port Port on which the server will listen
     */
    Server(unsigned short port);

    /**
     * @brief Stop the thread and the server
     */
    ~Server();

    /**
     * @brief Configure the socket and all the necessary thing for the server
     */
    void configureServer();

    /**
     * @brief Principal loop to send the update to the clients
     */
    void run();

    /**
     * @brief Stop the game loop
     */
    void stop();

    /**
     * @brief Listen for incomming message from clients
     */
    void messageListener();

    /**
     * @brief Handle the packets
     * @param packet Packet which will the contain the received message
     */
    void handlePacket(sf::Packet packet, const sf::IpAddress &sender,
                      unsigned short senderPort);

    /**
     * @brief Given a message, it checks the message type and call the
     * appropriate method
     * @param messageType The message to be checked
     * @param packet The received packet
     * @param sender IP Address of the sender
     * @param senderPort Port of the sender
     */
    void handleMessageType(const std::string &messageType, sf::Packet &packet,
                           const sf::IpAddress &sender,
                           unsigned short senderPort);

    /**
     * @brief To call when message type correspond to a disconnection, it delete
     * the client to the client list
     * @param sender IP address of the client
     * @param senderPort Port address of the client
     */
    void handleDisconnection(const sf::IpAddress &sender,
                             unsigned short senderPort);

    /**
     * @brief To call when message type correspond to a connection, it add the
     * client to the client list
     * @param sender IP address of the potential client
     * @param senderPort Port address of the potential client
     * @param packet The received packet
     */
    void handleConnectionRequest(const sf::IpAddress &sender,
                                 unsigned short senderPort, sf::Packet packet);

    /**
     * @brief Notify all clients connected to the server
     * @param packet The packet to send to all clients
     */
    void notifyPlayers(sf::Packet packet);

    /**
     * @brief This is the method called when the server received a packet of
     * type player, It re create and re direct the packet to the clients (except
     * the one who send it)
     * @param send An sf::IpAddress representing the ip address of the sender
     * @param senderPort An unsigned short representing the port of the sender
     * @param packet An sf::Packet containing the info about a player
     */
    void handlePlayerPacket(const sf::IpAddress &sender,
                            unsigned short senderPort, sf::Packet packet);

    /**
     * @brief This is the method called when the server received a packet of
     * type flash, It re create and re direct the packet to the clients (except
     * the one who send it)
     * @param send An sf::IpAddress representing the ip address of the sender
     * @param senderPort An unsigned short representing the port of the sender
     * @param packet An sf::Packet containing the info about a flash
     */
    void handleFlashPacket(const sf::IpAddress &sender,
                            unsigned short senderPort, sf::Packet packet);

    /**
     * @brief This is the method called when the server received a packet of
     * type missile, It re create and re direct the packet to the clients
     * (except the one who send it)
     * @param send An sf::IpAddress representing the ip address of the sender
     * @param senderPort An unsigned short representing the port of the sender
     * @param packet An sf::Packet containing the info about a missile
     */
    void handleMissilePacket(const sf::IpAddress &sender,
                             unsigned short senderPort, sf::Packet packet);

    /**
     * @brief This is the method called when the server received a packet of
     * type enemy, It re create and re direct the packet to the clients (except
     * the one who send it)
     * @param send An sf::IpAddress representing the ip address of the sender
     * @param senderPort An unsigned short representing the port of the sender
     * @param packet An sf::Packet containing the info about a enemy
     */
    void handleEnemyPacket(const sf::IpAddress &sender,
                           unsigned short senderPort, sf::Packet packet);

    /**
     * @brief This is the method called when the server received a packet of
     * type asteroid, It re create and re direct the packet to the clients
     * (except the one who send it)
     * @param send An sf::IpAddress representing the ip address of the sender
     * @param senderPort An unsigned short representing the port of the sender
     * @param packet An sf::Packet containing the info about a asteroid
     */
    void handleAsteroidPacket(const sf::IpAddress &sender,
                            unsigned short senderPort, sf::Packet packet);

    /**
     * @brief This is the method called when the server received a packet of
     * type smallAsteroid, It re create and re direct the packet to the clients
     * (except the one who send it)
     * @param send An sf::IpAddress representing the ip address of the sender
     * @param senderPort An unsigned short representing the port of the sender
     * @param packet An sf::Packet containing the info about a asteroid
     */
    void handleSmallAsteroidPacket(const sf::IpAddress &sender,
                            unsigned short senderPort, sf::Packet packet);

    /**
     * @brief This is the method called when the server received a packet of
     * type update:missile, It re create and re direct the packet to the clients
     * (except the one who send it)
     * @param send An sf::IpAddress representing the ip address of the sender
     * @param senderPort An unsigned short representing the port of the sender
     * @param packet An sf::Packet containing the info about a missile
     */
    void handleUpdatePlayerPacket(const sf::IpAddress &sender,
                            unsigned short senderPort, sf::Packet packet);
                          
    /**
     * @brief This is the method called when the server received a packet of
     * type update:enemy, It re create and re direct the packet to the clients
     * (except the one who send it)
     * @param send An sf::IpAddress representing the ip address of the sender
     * @param senderPort An unsigned short representing the port of the sender
     * @param packet An sf::Packet containing the info about a enemy
     */  
    void handleUpdateMissilePacket(const sf::IpAddress &sender,
                            unsigned short senderPort, sf::Packet packet);

    /**
     * @brief This is the method called when the server received a packet of
     * type update:asteroid, It re create and re direct the packet to the clients
     * (except the one who send it)
     * @param send An sf::IpAddress representing the ip address of the sender
     * @param senderPort An unsigned short representing the port of the sender
     * @param packet An sf::Packet containing the info about a asteroid
     */
    void handleUpdateEnemyPacket(const sf::IpAddress &sender,
                            unsigned short senderPort, sf::Packet packet);

    /**
     * @brief This is the method called when the server received a packet of
     * type update:asteroid, It re create and re direct the packet to the clients
     * (except the one who send it)
     * @param send An sf::IpAddress representing the ip address of the sender
     * @param senderPort An unsigned short representing the port of the sender
     * @param packet An sf::Packet containing the info about a asteroid
     */
    void handleUpdateAsteroidPacket(const sf::IpAddress &sender,
                            unsigned short senderPort, sf::Packet packet);

    /**
     * @brief It send a sf::Packet to all the clients except the one given in
     * parameter
     * @param packet An sf::Packet containing the data to be send
     * @param sender An sf::IpAddress containing the ip address of the client
     * which will not received the packet
     * @param senderPort An unsigned short representing the Port of the client
     * which will not received the packet
     */
    void notifyPlayersExcept(sf::Packet packet, const sf::IpAddress &sender,
                             unsigned short senderPort);

    /**
     * @brief Used to generate an id for a session
     * @return Return a string representing the session id
     */
    std::string generateSessionID();

  private:
    sf::UdpSocket socket;
    unsigned short port;
    std::atomic<bool> isRunning;
    std::thread messageReceiverThread;
    std::vector<std::pair<sf::IpAddress, unsigned short>> clients;
    std::mutex clientsMutex;
    std::mutex packetMutex;
};

#endif // !SERVER_HPP
