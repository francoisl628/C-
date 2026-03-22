    #ifndef ECSMANAGER_HPP
    #define ECSMANAGER_HPP

    #include <SFML/Graphics.hpp>
    #include <SFML/Audio.hpp>
    #include <SFML/Network.hpp>
    #include <vector>
    #include <map>
    #include <SFML/System/Vector2.hpp>
    #include "Entity.hpp"
    #include "Components.hpp"
    #include "Enums.hpp"
    #include "Resources.hpp"
    #include "Utilities.hpp"
    #include "Systems.hpp"
    #include "../RTypeClient/include/UDPClient.hpp"
    #include "../RTypeClient/INetworkListener.hpp"
    #include "../RTypeClient/INetworkInterface.hpp"
    #include <random>
    #include <unordered_set>


    class ECSManager : public INetworkListener {
    private:
        RenderContext renderContext;
        RenderSystem renderSystem;
        MovementSystem movementSystem;
        ControlSystem controlSystem;
        ControlShipSystem controlShipSystem;
        AnimationSystem animationSystem;
        ParallaxSystem parallaxSystem;
        CleanMissileSystem cleanMissileSystem;
        CleanAsteroidsSystem cleanAsteroidsSystem;
        RenderRectanglesSystem renderRectanglesSystem;
        CollisionSystem collisionSystem;
        EnnemySpawnSystem ennemySpawnSystem;
        AsteroidSpawnSystem asteroidSpawnSystem;
        StateSystem stateSystem;
        HealthSystem healthSystem;
        AudioSysteme audioSysteme;
        NetworkSystem networkSystem;
        AnimationShipSysteme animationShipSysteme;
        RenderTextSystem renderTextSystem;
        RenderButtonSystem renderButtonSystem;
        ButtonSysteme buttonSysteme;
        
        // Generate unique entity ids
        std::unordered_set<Entity> usedEntityIds;
        std::random_device rd;
        std::mt19937 gen;
        std::uniform_int_distribution<Entity> dis;
    public:
        /**
         * @brief Constructor for ECSManager.
         * @param win Reference to the game's render window.
         * @param networkInterface Pointer to the network interface.
         */
        ECSManager(sf::RenderWindow& win, INetworkInterface* networkInterface);

        /**
         * @brief Destructor for ECSManager.
         */
        ~ECSManager() = default;

        /**
         * @brief Map that associates entities with their components.
         * Each entity is mapped to a vector of components it possesses.
         */
        std::map<Entity, std::vector<IComponent*>> entityComponents;

        /**
         * @brief Map that stores loaded textures by their unique names.
         * Textures can be retrieved for rendering game entities.
         */
        std::map<std::string, sf::Texture> textures;

        /**
         * @brief Map that stores loaded sound buffers by their unique names.
         * Sound buffers can be used for playing in-game sounds.
         */
        std::map<std::string, sf::SoundBuffer> sounds;
        std::map<std::string, sf::Font> fonts;
        INetworkInterface* networkInterface;
        SceneType sceneType = SceneType::Menu;

        /**
         * @brief Initialize the game components and resources.
         * This method is called at the start of the game.
         */
        void initialize();

        /**
         * @brief Update the game state.
         * This method is called in each frame to update the game logic.
         */
        void update();

        /**
         * @brief Handle user input.
         * This method processes user input events.
         */
        void handleInput();

        /**
         * @brief Render the game.
         * This method is responsible for rendering game entities on the screen.
         */
        void render();

        /**
         * @brief Cleanup and release resources.
         * This method is called when the game is exiting to release resources and perform cleanup.
         */
        void cleanup();
        // Utility Methods

        /**
         * @brief Get the rendering context.
         * @return The rendering context used for rendering game entities.
         */
        RenderContext getContext();

        /**
         * @brief Get the rendering system.
         * @return The rendering system responsible for rendering game entities.
         */
        RenderSystem getRenderSystem();

        /**
         * @brief Get the movement system.
         * @return The movement system responsible for handling entity movement.
         */
        MovementSystem getMovementSystem();

        /**
         * @brief Get the control system.
         * @return The control system responsible for handling user input controls.
         */
        ControlSystem getControlSystem();

        /**
         * @brief Get the control ship system.
         * @return The control ship system responsible for ship-specific controls.
         */
        ControlShipSystem getControlShipSystem();

        /**
         * @brief Get the animation system.
         * @return The animation system responsible for managing entity animations.
         */
        AnimationSystem getAnimationSystem();

        /**
         * @brief Get the parallax system.
         * @return The parallax system responsible for parallax background effects.
         */
        ParallaxSystem getParallaxSystem();

        // Resource Management

        /**
         * @brief Manage game resources.
         * This method allows you to manage resources (e.g., load, unload) based on the provided resource and action.
         * @param resource The resource to manage.
         * @param action The action to perform on the resource (e.g., load, unload).
         */
        void manageResources(const Resource& resource, ResourceAction action);

        /**
         * @brief Get a texture by name.
         * Retrieve a texture from the resource manager by its unique name.
         * @param name The name of the texture to retrieve.
         * @return The reference to the requested texture.
         */
        sf::Texture& getTexture(const std::string& name);

        /**
         * @brief Get a sound buffer by name.
         * Retrieve a sound buffer from the resource manager by its unique name.
         * @param name The name of the sound buffer to retrieve.
         * @return The reference to the requested sound buffer.
         */
        sf::SoundBuffer& getSound(const std::string& name);
        sf::Font& getFont(const std::string& name);
        // Network
        void onEntityCreatedPlayer(float x, float y, std::uint32_t id) override;
        void onEntityCreatedFlash(float x, float y, std::uint32_t id) override;
        void onEntityCreatedMissile(float x, float y, std::uint32_t id) override;
        void onEntityCreatedEnemy(float x, float y, std::uint32_t id) override;
        void onEntityCreatedAsteroid(float x, float y, float dx, float dy, std::uint32_t id) override;
        void onEntityCreatedSmallAsteroid(float x, float y, float dx, float dy, std::uint32_t id) override;
        void onEntityUpdatedPlayer(float x, float y, std::uint32_t id) override;
        void onEntityUpdated(float x, float y, std::uint32_t id) override;
        // RegistryManager
        Entity createEntity(std::uint32_t requestedId = 0);
        void addParallax(const std::string& name, const sf::Vector2f& position, int order);
        void addPlayer(const sf::Vector2f& position);

        /**
         * @brief Add a missile entity to the game.
         * This method adds a missile entity to the game with the specified initial position.
         * @param position The initial position of the missile entity.
         */
        void addMissile(const sf::Vector2f& position);

        /**
         * @brief Add a flash entity to the game.
         * This method adds a flash entity to the game with the specified initial position.
         * @param position The initial position of the flash entity.
         */
        void addFlash(const sf::Vector2f& position);

        /**
         * @brief Add an enemy entity to the game.
         * This method adds an enemy entity to the game with the specified initial position.
         * @param position The initial position of the enemy entity.
         */
        void addEnnemy(const sf::Vector2f& position);

        /**
         * @brief Delete an entity from the game.
         * This method deletes the specified entity from the game.
         * @param entity The unique identifier of the entity to be deleted.
         */
        void deleteEntity(const Entity& entity);

        /**
         * @brief Add a component to an entity.
         * This method associates a given component with a specified entity.
         * @param entity The unique identifier of the entity.
         * @param component A pointer to the component to be added.
         */
        void addComponent(const Entity& entity, IComponent *component);

        /**
         * @brief Remove components from an entity based on a filter.
         * This method removes components from the specified entity based on a given filter.
         * @param entity The unique identifier of the entity.
         * @param filter The filter specifying which components to remove.
         */
        void removeComponents(const Entity& entity, const ComponentFilter& filter);

        /**
         * @brief Get a list of entities with specific components.
         * This method returns a list of entities that have components matching a given filter.
         * @param filter The filter specifying which components to look for.
         * @return A vector of entities that meet the filter criteria.
         */
        std::vector<Entity> getEntitiesWithComponents(const ComponentFilter& filter);

        /**
         * @brief Get all components of an entity.
         * This method retrieves all components associated with the specified entity.
         * @param entity The unique identifier of the entity.
         * @return A vector of pointers to the components associated with the entity.
         */
        std::vector<IComponent*> getComponents(const Entity& entity);

        /**
         * @brief Get a specific component of an entity.
         * This method retrieves a specific component associated with the specified entity.
         * @param entity The unique identifier of the entity.
         * @param type The type of the component to retrieve.
         * @return A pointer to the requested component, or nullptr if not found.
         */
        IComponent* getComponent(const Entity& entity, const ComponentType& type);
        void clearManager();
        std::vector<Entity> getSortedEntities();
    };

    #endif // ECSMANAGER_HPP