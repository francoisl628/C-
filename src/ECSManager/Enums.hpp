#ifndef ENUMS_HPP
#define ENUMS_HPP

/**
 * @brief Enumerates the possible types of game entities.
 * This enum defines the different types of entities that can exist in the game.
 * Each entity type corresponds to a specific game object or element.
 */
enum EntityType {
    Player,
    Missile,
    Parallax,
    Ennemy,
    Asteroid,
    Flash,
    SmallAsteroid,
    None,
};

/**
 * @brief Enumerates the possible types of components used in the ECS (Entity-Component-System) architecture.
 * This enum defines the various types of components that can be attached to game entities.
 * Each component type represents a specific aspect or behavior of an entity in the game.
 */
enum class ComponentType {
    Position,
    Velocity,
    Health,
    Sprite,
    Projectile,
    RectangleShape,
    TypeTag,
    Animation,
    Collider,
    ColliderSort,
    DeltaTime,
    RectAnimation,
    Rect,
    EnnemySpawn,
    AsteroidSpawn,
    State,
    ShipAnnex,
    InputControl,
    Audio,
    AudioState,
    Network,
    RenderOrder,
    TextComponent,
};

enum class ResourceType {
    Texture,
    Sound,
    Music,
    Shader,
    Font,
};

/**
 * @brief Enumerates the possible states for entities in the game.
 * This enum defines the various states that entities can be in during gameplay.
 * Each state represents a specific condition or situation an entity can experience.
 */
enum class StateType {
    Alive,
    Explosion,
    Explosing,
    Dead,
};

/**
 * @brief Enumerates the possible resource actions.
 * This enum defines the actions that can be performed on game resources.
 * Each action represents an operation that can be applied to a resource, such as loading, unloading, or reloading.
 */
enum class ResourceAction {
    Load,
    Unload,
    Reload,
};

/**
 * @brief Enumerates the possible shapes for game entities.
 * This enum defines different shapes that game entities can have.
 * It helps in distinguishing between entities with various geometric shapes.
 */
enum class Shape {
    Rectangle,
    Circle,
};

/**
 * @brief Enumerates the modes of animation for game entities.
 * This enum defines different animation modes that can be applied to game entities.
 * It helps in specifying how animations should be played or applied to entities.
 */
enum class ModeAnimation {
    Frames,
    Rect,
};

/**
 * @brief Enumerates the types of explosions for game entities.
 * This enum defines different types of explosions that can occur in the game.
 * It helps in categorizing explosions based on their size or intensity.
 */
enum class ExplosionType {
    None,
    Small,
    Big,
};

/**
 * @brief Enumerates the types of colliders for game entities.
 * This enum defines different types of colliders that can be associated with game entities.
 * It helps in categorizing colliders based on their intended purpose or interaction.
 */
enum class ColliderType {
    Missile,
    SmallAsteroid,
    Asteroid,
    Ship,
    Player,
};

/**
 * @brief Enumerates the states for network communication.
 * This enum defines different states for managing network communication within the game.
 * It helps in indicating whether an entity is to be created or updated in the network.
 */
enum class NetworkState {
    toCreate,
    toUpdate,
    None,
};

enum class ButtonState { 
    Normal,
    Hovered,
    Pressed,
};

enum class ActionButton {
    SceneSolo,
    SceneMulti,
    Quit,
    None,
};

enum class  SceneType {
    Menu,
    Solo,
    Multi,
    MenuLoaded,
    SoloLoaded,
    MultiLoaded,
    None,
};
#endif // ENUMS_HPP