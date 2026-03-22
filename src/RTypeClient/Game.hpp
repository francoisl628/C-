/*
** EPITECH PROJECT, 2023
** B-CPP-500-LIL-5-2-rtype-maxence.canler
** File description:
** Game
*/

#ifndef GAME_HPP_
#define GAME_HPP_
#include "../ECSManager/ECSManager.hpp"
#include "include/UDPClient.hpp"

/**
 * @brief Class representing the game logic and state management.
 */
class Game {
  public:
    /**
     * @brief Constructs the game with a reference to an ECSManager.
     * @param manager Reference to the ECSManager which manages entities and components.
     */
    Game(ECSManager &manager);

    /**
     * @brief Default destructor.
     */
    ~Game() = default;

    // Reference to the ECSManager for entity and component management.
    ECSManager &manager;

    /**
     * @brief Retrieves the current delta time.
     * @return Current delta time as a float.
     */
    float getDeltaTime();

    /**
     * @brief Sets a new delta time and updates relevant components.
     * @param newDeltaTime New delta time to set.
     */
    void setDeltaTime(float newDeltaTime);

    /**
     * @brief Clears all stored SFML events.
     */
    void clearEvents();

    /**
     * @brief Retrieves the current list of SFML events.
     * @return A vector of sf::Event.
     */
    std::vector<sf::Event> getEvents();

    /**
     * @brief Stores new SFML events and updates relevant components.
     * @param newEvents New SFML event to store.
     */
    void setEvents(sf::Event &newEvents);
    void loadResources();
    void loadSceneMenu();
    void loadSceneSolo();
    void loadSceneMulti();
    void ckeckforSceneChange();

  private:
    std::vector<sf::Event> events;
    float deltaTime;
};

#endif /* !GAME_HPP_ */
