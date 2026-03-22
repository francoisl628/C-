/*
** EPITECH PROJECT, 2024
** B-CPP-500-LIL-5-2-rtype-maxence.canler
** File description:
** INetworkInterface
*/

#ifndef INETWORKINTERFACE_HPP_
#define INETWORKINTERFACE_HPP_

#include <SFML/Network.hpp>
#include <cstdint>

/**
 * @brief Interface for network communications, defining methods for sending and creating different types of packets.
 */
class INetworkInterface {
public:
    /**
     * @brief Sends a packet over the network.
     * @param packet Packet to be sent.
     * @return True if sending is successful, false otherwise.
     */
    virtual bool send(sf::Packet &packet) = 0;
    virtual bool getisHost() = 0;
    virtual sf::Packet createPlayerPacket(float x, float y, std::uint32_t id) = 0;
    virtual sf::Packet createMissilePacket(float x, float y, std::uint32_t id) = 0;
    virtual sf::Packet createFlashPacket(float x, float y, std::uint32_t id) = 0;
    virtual sf::Packet createEnemyPacket(float x, float y, std::uint32_t id) = 0;
    virtual sf::Packet createAsteroidPacket(float x, float y, float dx, float dy, std::uint32_t id) = 0;
    virtual sf::Packet createSmallAsteroidPacket(float x, float y, float dx, float dy, std::uint32_t id) = 0;
    virtual sf::Packet updatePlayerPacket(float x, float y, std::uint32_t id) = 0;
    virtual sf::Packet updateMissilePacket(float x, float y, std::uint32_t id) = 0;
    virtual sf::Packet updateEnemyPacket(float x, float y, std::uint32_t id) = 0;
    virtual sf::Packet updateAsteroidPacket(float x, float y, float dx, float dy, std::uint32_t id) = 0;
    virtual ~INetworkInterface() {}

        
};

#endif /* !INETWORKINTERFACE_HPP_ */
