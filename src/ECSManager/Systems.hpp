#ifndef SYSTEMS_HPP
#define SYSTEMS_HPP

#include "../RTypeClient/tools.hpp"
#include "Components.hpp"
#include "Entity.hpp"
#include "Resources.hpp"
#include "Utilities.hpp"

#include <iostream>
#include <vector>

class ECSManager;

/**
 * @brief Represents the rendering context for the game.
 * The `RenderContext` struct encapsulates the rendering window used for drawing game entities.
 * It allows easy access to the rendering window within various rendering systems.
 */
struct RenderContext {
    sf::RenderWindow &window;

    /**
     * @brief Constructs a `RenderContext` with a rendering window.
     * @param renderWindow Reference to the rendering window.
     */
    RenderContext(sf::RenderWindow &renderWindow) : window(renderWindow) {}
};

/**
 * @brief Manages the movement of game entities.
 * The `MovementSystem` class handles the update of game entities' movement based on their velocity.
 * It is responsible for moving entities according to their current velocity.
 */
class MovementSystem {
  public:
    /**
     * @brief Constructs a `MovementSystem`.
     * The constructor initializes the `MovementSystem` instance.
     */
    MovementSystem() = default;

    /**
     * @brief Updates the movement of game entities.
     * This function is called to update the positions of game entities based on their velocity.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void update(ECSManager &manager);
};


/**
 * @brief Manages network-related functionality.
 * The `NetworkSystem` class handles network-related operations, such as entity creation and updates.
 * It is responsible for synchronizing game state with a network interface.
 */
class NetworkSystem {
public:
    /**
     * @brief Constructs a `NetworkSystem`.
     * The constructor initializes the `NetworkSystem` instance.
     */
    NetworkSystem() = default;

    /**
     * @brief Updates network-related functionality.
     * This function is called to perform network-related updates, such as entity creation and updates.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void update(ECSManager &manager);
};

/**
 * @brief Manages entity states within the game.
 * The `StateSystem` class is responsible for managing the states of various entities in the game.
 * It handles transitions between different entity states, such as alive, explosion, and dead.
 */
class StateSystem {
  public:
    /**
     * @brief Constructs a `StateSystem`.
     * The constructor initializes the `StateSystem` instance.
     */
    StateSystem() = default;
    /**
     * @brief Updates entity states.
     * This function is called to update the states of game entities, such as transitioning from alive to explosion.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void update(ECSManager &manager);
};

/**
 * @brief Renders rectangles within the game.
 * The `RenderRectanglesSystem` class is responsible for rendering rectangles as part of the game's graphics.
 * It is used to display rectangular shapes on the game window.
 */
class RenderRectanglesSystem {
  public:
    /**
     * @brief Constructs a `RenderRectanglesSystem`.
     * The constructor initializes the `RenderRectanglesSystem` instance.
     */
    RenderRectanglesSystem() = default;
    /**
     * @brief Renders rectangles.
     * This function is called to render rectangular shapes on the game window.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void render(ECSManager &manager);
};

/**
 * @brief Manages audio within the game.
 * The `AudioSysteme` class is responsible for managing audio in the game.
 * It handles audio playback, volume control, and other audio-related functionalities.
 */
class AudioSysteme {
  public:
    /**
     * @brief Constructs an `AudioSysteme`.
     * The constructor initializes the `AudioSysteme` instance.
     */
    AudioSysteme() = default;
    /**
     * @brief Updates audio components.
     * This function is called to update audio-related components and functionalities in the game.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void update(ECSManager &manager);
};

class AnimationShipSysteme {
  public:
    AnimationShipSysteme() = default;
    void update(ECSManager &manager);
};

class RenderSystem {
  public:
    /**
     * @brief Constructs a `RenderSystem`.
     * The constructor initializes the `RenderSystem` instance.
     */
    RenderSystem() = default;
    /**
     * @brief Renders game entities.
     * This function is called to render game entities onto the game window.
     * It updates the visual representation of entities based on their components.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void render(ECSManager &manager);
};

/**
 * @brief Manages the spawning of enemy entities.
 * The `EnnemySpawnSystem` class is responsible for spawning enemy entities in the game world.
 * It controls the timing and conditions for creating new enemy entities.
 */
class EnnemySpawnSystem {
  public:
    /**
     * @brief Constructs an `EnnemySpawnSystem`.
     * The constructor initializes the `EnnemySpawnSystem` instance.
     */
    EnnemySpawnSystem() = default;
    /**
     * @brief Updates the enemy spawning logic.
     * This function is called to manage the spawning of enemy entities in the game world.
     * It controls when and where new enemy entities should be created.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void update(ECSManager &manager);
};

/**
 * @brief Manages the spawning of asteroid entities.
 * The `AsteroidSpawnSystem` class is responsible for spawning asteroid entities in the game world.
 * It controls the timing and conditions for creating new asteroid entities.
 */
class AsteroidSpawnSystem {
  public:
    /**
     * @brief Constructs an `AsteroidSpawnSystem`.
     * The constructor initializes the `AsteroidSpawnSystem` instance.
     */
    AsteroidSpawnSystem() = default;
    /**
     * @brief Updates the asteroid spawning logic.
     * This function is called to manage the spawning of asteroid entities in the game world.
     * It controls when and where new asteroid entities should be created.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void update(ECSManager &manager);
};

/**
 * @brief Manages collision detection and resolution between entities.
 * The `CollisionSystem` class is responsible for detecting and resolving collisions
 * between different entities in the game world.
 * It ensures that entities interact with each other correctly based on their collision properties.
 */
class CollisionSystem {
  public:
    /**
     * @brief Constructs a `CollisionSystem`.
     * The constructor initializes the `CollisionSystem` instance.
     */
    CollisionSystem() = default;
    /**
     * @brief Initializes the collision system.
     * This function is called to set up any initial conditions or configurations for collision detection.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void initialize(ECSManager &manager);
    /**
     * @brief Updates collision detection and resolution.
     * This function is called to continuously check for collisions between entities
     * and resolve them if necessary to maintain gameplay consistency.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void update(ECSManager &manager);
};

/**
 * @brief Manages the control and behavior of player-controlled ships.
 * The `ControlShipSystem` class is responsible for handling player input and controlling the behavior
 * of ships controlled by the player. It ensures that player-controlled ships respond correctly to user input.
 */
class ControlShipSystem {
  public:
    /**
     * @brief Constructs a `ControlShipSystem`.
     * The constructor initializes the `ControlShipSystem` instance.
     */
    ControlShipSystem() = default;
    /**
     * @brief Updates the control and behavior of player-controlled ships.
     * This function is called periodically to update the behavior of ships that are controlled by the player.
     * It processes user input and adjusts ship behavior accordingly.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void update(ECSManager &manager);
};

/**
 * @brief Handles user input and controls entity behavior.
 * The `ControlSystem` class is responsible for processing user input and controlling the behavior of entities
 * based on that input. It ensures that entities respond to user actions correctly.
 */
class ControlSystem {
  public:
    /**
     * @brief Constructs a `ControlSystem`.
     * The constructor initializes the `ControlSystem` instance.
     */
    ControlSystem() = default;
    /**
     * @brief Handles user input and controls entity behavior.
     * This function is called to process user input and control the behavior of entities in the game.
     * It adjusts the behavior of entities based on user actions.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void handleInput(ECSManager &manager);
};

/**
 * @brief Manages and updates entity animations.
 * The `AnimationSystem` class is responsible for managing and updating entity animations in the game.
 * It ensures that entities play animations correctly based on their current state and conditions.
 */
class AnimationSystem {
  public:
    /**
     * @brief Constructs an `AnimationSystem`.
     * The constructor initializes the `AnimationSystem` instance.
     */
    AnimationSystem() = default;
    /**
     * @brief Updates entity animations.
     * This function is called to update entity animations based on their current state and conditions.
     * It ensures that entities play animations correctly to represent their behavior in the game.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void update(ECSManager &manager);
};

/**
 * @brief Cleans up missile entities.
 * The `CleanMissileSystem` class is responsible for cleaning up missile entities in the game.
 * It removes missiles that have gone out of bounds or are no longer needed to free up resources.
 */
class CleanMissileSystem {
  public:
    /**
     * @brief Constructs a `CleanMissileSystem`.
     * The constructor initializes the `CleanMissileSystem` instance.
     */
    CleanMissileSystem() = default;
    /**
     * @brief Cleans up missile entities.
     * This function is called to remove missile entities that have gone out of bounds or are no longer needed.
     * It helps maintain a clean and efficient game state by freeing up resources.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void cleanup(ECSManager &manager);
};

/**
 * @brief Cleans up asteroid entities.
 * The `CleanAsteroidsSystem` class is responsible for cleaning up asteroid entities in the game.
 * It removes asteroids that have gone out of bounds or are no longer needed to free up resources.
 */
class CleanAsteroidsSystem {
  public:
    /**
     * @brief Constructs a `CleanAsteroidsSystem`.
     * The constructor initializes the `CleanAsteroidsSystem` instance.
     */
    CleanAsteroidsSystem() = default;
    /**
     * @brief Cleans up asteroid entities.
     * This function is called to remove asteroid entities that have gone out of bounds or are no longer needed.
     * It helps maintain a clean and efficient game state by freeing up resources.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void cleanup(ECSManager &manager);
};

/**
 * @brief Manages the parallax effect in the game.
 * The `ParallaxSystem` class is responsible for creating the parallax effect in the game,
 * which gives the illusion of depth by moving background layers at different speeds.
 */
class ParallaxSystem {
  public:
    /**
     * @brief Constructs a `ParallaxSystem`.
     * The constructor initializes the `ParallaxSystem` instance.
     */
    ParallaxSystem() = default;
    /**
     * @brief Updates the parallax effect.
     * This function is called to update the parallax effect by moving background layers at different speeds,
     * creating the illusion of depth in the game world.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void update(ECSManager &manager);
};

/**
 * @brief Manages the health of entities in the game.
 * The `HealthSystem` class is responsible for managing the health of entities in the game.
 * It updates the health status of entities based on various conditions and game logic.
 */
class HealthSystem {
  public:
    /**
     * @brief Constructs a `HealthSystem`.
     * The constructor initializes the `HealthSystem` instance.
     */
    HealthSystem() = default;
    /**
     * @brief Updates the health of entities.
     * This function is called to update the health of entities in the game based on various conditions and game logic.
     * @param manager Reference to the ECS manager controlling the game entities.
     */
    void update(ECSManager &manager);
};

class RenderTextSystem {
  public:
    RenderTextSystem() = default;
    void render(ECSManager &manager);
};

class RenderButtonSystem {
  public:
    RenderButtonSystem() = default;
    void render(ECSManager &manager);
};

class ButtonSysteme {
  public:
    ButtonSysteme() = default;
    void update(ECSManager &manager);
};

#include "ECSManager.hpp"

#endif // SYSTEMS_HPP
