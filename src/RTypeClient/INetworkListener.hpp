/*
** EPITECH PROJECT, 2024
** B-CPP-500-LIL-5-2-rtype-maxence.canler
** File description:
** INetworkListener
*/

#ifndef INETWORKLISTENER_HPP_
#define INETWORKLISTENER_HPP_
#include <cstdint>

/**
 * @brief Interface for listening to network events related to entities.
 */
class INetworkListener {
public:
    virtual void onEntityCreatedPlayer(float x, float y, std::uint32_t id) = 0;
    virtual void onEntityCreatedFlash(float x, float y, std::uint32_t id) = 0;
    virtual void onEntityCreatedMissile(float x, float y, std::uint32_t id) = 0;
    virtual void onEntityCreatedEnemy(float x, float y, std::uint32_t id) = 0;
    virtual void onEntityCreatedAsteroid(float x, float y, float dx, float dy, std::uint32_t id) = 0;
    virtual void onEntityCreatedSmallAsteroid(float x, float y, float dx, float dy, std::uint32_t id) = 0;
    virtual void onEntityUpdatedPlayer(float x, float y, std::uint32_t id) = 0;
    virtual void onEntityUpdated(float x, float y, std::uint32_t id) = 0;
};

#endif /* !INETWORKLISTENER_HPP_ */
