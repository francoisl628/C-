#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <SFML/Network.hpp>
#include <iostream>
#include <thread>
#include "../INetworkListener.hpp"
#include "../INetworkInterface.hpp"
#include "../../ECSManager/ECSManager.hpp"

class UDPClient : public INetworkInterface{
    public:
        /**
         * @brief Create a default udp client with port 54000 and address 127.0.0.1
        */
        UDPClient();    

    /**
     * @brief Given the parameter it configure the class for the server
     * @param port The port the server is listenning on
     * @param server_address The address of the server by default, 127.0.0.1
     */
    UDPClient(unsigned short port, const std::string server_address);

    /**
     * @brief Deconnect from the server
     */
    ~UDPClient();

    /**
     * @brief It run the necessary method to connect to the server and listen
     * for packet
     */
    void run();

    void setNetworkListener(INetworkListener* listener);
    /**
     * @brief Launch the thread to listen for the server update of the game
    */
    void startListening();

    /**
     * @brief Try connecting to the server
     * @return True if the connection succeed else False
     */
    bool connectToServer();

    /**
     * @brief Send a packet to disconnect to the server
     */
    void disconnectFromServer();

    /**
     * @brief Principal loop launch in separate thread to listen for updates
     */
    void listenForUpdates();

    /**
     * @brief Send data to the server in binary
     * @param packet The packet to send to the server
     * @return True if the packet sent successfully else False
    */
    bool send(sf::Packet &packet) override;

    /**
     * @brief Generate a clientID
     * @return Return the string containing the clientID
     */
    std::string generateClientID();

    /**
     * @brief It process and handle the given packet
     * @param packet The packet to be treated
     */
    void processReceivedPacket(sf::Packet &packet);

    /**
     * @brief Create a packet containing the informations to create connection
     * with the correct format
     * @return Return the created packet
     */
    sf::Packet createConnectionPacket();

    /**
     * @brief Create a packet containing the informations to create
     * disconnection with the correct format
     * @return Return the created packet
     */
    sf::Packet createDisconnectionPacket();

    /**
     * @brief Create a player packet based on the given parameter
     * @param x Position on the x axe of the player
     * @param y Position on the y axe of the player
     * @param health Int representing the health of the player
     * @return Return a packet containing the stat of the player
    */
    sf::Packet createPlayerPacket(float x, float y, std::uint32_t id) override;

    /**
     * @brief Create a missile packet based on the given parameter
     * @param x Position on the x axe of the missile
     * @param y Position on the y axe of the missile
     * @return Return a packet containing the data of a missile entity
    */
    sf::Packet createMissilePacket(float x, float y, std::uint32_t id) override;

    /**
     * @brief Create an enemy packet based on the given parameter
     * @param x Position on the x axe of the enemy
     * @param y Position on the y axe of the enemy
     * @param health Health of the enemy
     * @return Return a packet containing the data of an enemy
    */
    sf::Packet createEnemyPacket(float x, float y, std::uint32_t id) override;

    /**
     * @brief Create a flash packet based on the given parameter
     * @param x Position on the x axe of the flash
     * @param y Position on the y axe of the flash
     * @return Return a packet containing the data of a flash entity
    */
    sf::Packet createFlashPacket(float x, float y, std::uint32_t id) override;    

    /**
     * @brief Create an asteroid packet based on the given parameter
     * @param x Position on the x axe of the asteroid
     * @param y Position on the y axe of the asteroid
     * @param dx Speed on the x axe of the asteroid
     * @param dy Speed on the y axe of the asteroid
     * @return Return a packet containing the data of an asteroid entity
    */
    sf::Packet createAsteroidPacket(float x, float y, float dx, float dy, std::uint32_t id) override;    

    sf::Packet createSmallAsteroidPacket(float x, float y, float dx, float dy, std::uint32_t id) override;
    sf::Packet updatePlayerPacket(float x, float y, std::uint32_t id) override;
    sf::Packet updateMissilePacket(float x, float y, std::uint32_t id) override;
    sf::Packet updateEnemyPacket(float x, float y, std::uint32_t id) override;
    sf::Packet updateAsteroidPacket(float x, float y, float dx, float dy, std::uint32_t id) override;
    /**
     * @brief The goal is to recreate or change a player from the received packet.
     * The packet contain the data of a player
     * @param packet The packet containing the data of the player
     * @return None for now, but later it must return a struct/class of a player entity,
     * Or create one in himself
    */
    void handlePlayerPacket(sf::Packet packet);

    void handleFlashPacket(sf::Packet packet);

    /**
     * @brief The goal is to recreate or change a missile from the received packet.
     * The packet contain the data of a missile
     * @param packet The packet containing the data of the missile
     * @return None for now, but later it must return a struct/class of a missile entity,
     * Or create one in himself
    */
    void handleMissilePacket(sf::Packet packet);

    /**
     * @brief The goal is to recreate or change an enemy from the received packet.
     * The packet contain the data of an enemy
     * @param packet The packet containing the data of the enemy
     * @return None for now, but later it must return a struct/class of an enemy entity,
     * Or create one in himself
    */
    void handleEnemyPacket(sf::Packet packet);

    /**
     * @brief The goal is to recreate or change an asteroid from the received packet.
     * The packet contain the data of an asteroid
     * @param packet The packet containing the data of the asteroid
     * @return None for now, but later it must return a struct/class of an asteroid entity,
     * Or create one in himself
    */
    void handleAsteroidPacket(sf::Packet packet);

    void handleSmallAsteroidPacket(sf::Packet packet);
    void handleUpdatePlayer(sf::Packet packet);
    void handleUpdateMissile(sf::Packet packet);
    void handleUpdateEnemy(sf::Packet packet);
    void handleUpdateAsteroid(sf::Packet packet);

    /**
     * @brief This is the method call when we received a packet from the server
     * about connection, It tell us if the connection succeed and if we are the
     * host or not
     * @param packet An sf::Packet containing the info about the connection
     */
    void handleConnectionResponse(sf::Packet &packet);

    /**
     * @brief This is the method called when we received a packet that give us
     * the host role, it allow us to create enemy packet
     */
    void becomeHost();

    bool getisHost() override;

    private:
        bool isHost = false;
        std::atomic<bool> isRunning;
        unsigned short port;
        sf::IpAddress address;
        sf::UdpSocket socket;
        INetworkListener* listener;
};

#endif // !CLIENT_HPP