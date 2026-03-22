/*
** EPITECH PROJECT, 2024
** B-CPP-500-LIL-5-2-rtype-maxence.canler
** File description:
** tools
*/

#ifndef TOOLS_HPP_
#define TOOLS_HPP_

#include <SFML/Graphics.hpp>
#include <random>
#include <cstdint>

/**
 * @brief Structure to hold spawn information for objects in the game, like asteroids.
 */
struct SpawnInfo {
    sf::Vector2f position;
    sf::Vector2f direction;
};

bool pixelPerfectCollision(const sf::Sprite& sprite1, const sf::Sprite& sprite2);

/**
 * @brief Generates spawn information for an asteroid.
 * @param window Reference to the SFML render window to determine spawn boundaries.
 * @return Spawn information including position and direction for the asteroid.
 */
SpawnInfo generateAsteroidSpawn(const sf::RenderWindow& window);

#endif /* !TOOLS_HPP_ */
