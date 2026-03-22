#ifndef COMPONENTS_HPP
#define COMPONENTS_HPP

#include "Entity.hpp"
#include "Enums.hpp"

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
#include "../RTypeClient/tools.hpp"

/**
 * @brief Interface for components in the ECS system.
 *        All components should inherit from IComponent.
 */
class IComponent {
  public:
    /**
     * @brief Virtual destructor for safe polymorphic deletion.
     */
    virtual ~IComponent() = default;

    /**
     * @brief Pure virtual method to get the type of the component as a string.
     * @return String representing the component's type.
     */
    virtual std::string getType() const = 0;
};

/**
 * @brief Component representing the type of an entity.
 *        Inherits from the IComponent interface.
 */
struct TypeTag : public IComponent {
    EntityType type;

    /**
     * @brief Default constructor.
     */
    TypeTag() = default;

    /**
     * @brief Constructor that initializes a TypeTag with a specific EntityType.
     * @param type The type of the entity.
     */
    TypeTag(EntityType type) : type(type) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the TypeTag component.
     */
    std::string getType() const override { return "TypeTag"; }
};

/**
 * @brief Component representing the state of an entity.
 *        Inherits from the IComponent interface.
 */
struct State : public IComponent {
    StateType state;
    ExplosionType explosionType;

    /**
     * @brief Default constructor.
     */
    State() = default;

    /**
     * @brief Constructor initializing State with specific StateType and ExplosionType.
     * @param state The state of the entity.
     * @param explosionType The type of explosion associated with the entity.
     */
    State(StateType state, ExplosionType explosionType)
        : state(state), explosionType(explosionType) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the State component.
     */
    std::string getType() const override { return "State"; }
};

/**
 * @brief Component for storing the position of an entity in the game world.
 *        Inherits from the IComponent interface.
 */
struct Position : public IComponent {
    float x, y;

    /**
     * @brief Default constructor.
     */
    Position() = default;

    /**
     * @brief Constructor initializing Position with specific x and y coordinates.
     * @param x The x-coordinate of the entity.
     * @param y The y-coordinate of the entity.
     */
    Position(float x, float y) : x(x), y(y) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the Position component.
     */
    std::string getType() const override { return "Position"; }
};

/**
 * @brief Component for storing the velocity of an entity in the game world.
 *        Inherits from the IComponent interface.
 */
struct Velocity : public IComponent {
    float dx, dy;

    /**
     * @brief Default constructor.
     */
    Velocity() = default;

    /**
     * @brief Constructor initializing Velocity with specific x and y directional velocities.
     * @param dx The x-direction velocity.
     * @param dy The y-direction velocity.
     */
    Velocity(float dx, float dy) : dx(dx), dy(dy) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the Velocity component.
     */
    std::string getType() const override { return "Velocity"; }
};

/**
 * @brief Component for storing the health value of an entity in the game.
 *        Inherits from the IComponent interface.
 */
struct Health : public IComponent {
    int value;

    /**
     * @brief Default constructor.
     */
    Health() = default;

    /**
     * @brief Constructor initializing Health with a specific health value.
     * @param value The health value to set.
     */
    Health(int value) : value(value) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the Health component.
     */
    std::string getType() const override { return "Health"; }
};

/**
 * @brief Component for representing the visual sprite of an entity in the game.
 *        Inherits from the IComponent interface.
 */
struct Sprite : public IComponent {
    sf::Sprite sprite;
    sf::Vector2f size;
    sf::IntRect rect;
    float rotation;

    /**
     * @brief Default constructor.
     */
    Sprite() = default;

    /**
     * @brief Constructor initializing Sprite with a specific sprite, size, rect, and rotation.
     * @param sprite The sprite object.
     * @param size The size of the sprite.
     * @param rect The rectangular area of the sprite's texture.
     * @param rotation The rotation angle of the sprite (default is 0).
     */
    Sprite(const sf::Sprite &sprite, const sf::Vector2f &size,
           const sf::IntRect &rect, float rotation = 0)
        : sprite(sprite), size(size), rect(rect), rotation(rotation) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the Sprite component.
     */
    std::string getType() const override { return "Sprite"; }
};

/**
 * @brief Component for representing a rectangular shape with fill and outline colors.
 *        Inherits from the IComponent interface.
 */
struct RectangleShape : public IComponent {
    sf::Color fill;
    sf::Color outline;
    float outlineThickness;

    /**
     * @brief Default constructor.
     */
    RectangleShape() = default;

    /**
     * @brief Constructor initializing RectangleShape with specific fill, outline, and outline thickness.
     * @param fill The fill color of the rectangle.
     * @param outline The outline color of the rectangle.
     * @param outlineThickness The thickness of the outline.
     */
    RectangleShape(const sf::Color &fill, const sf::Color &outline,
                   float outlineThickness)
        : fill(fill), outline(outline), outlineThickness(outlineThickness) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the RectangleShape component.
     */
    std::string getType() const override { return "RectangleShape"; }
};

/**
 * @brief Component for representing a collision detection area.
 *        Inherits from the IComponent interface.
 */
struct Collider : public IComponent {
    sf::FloatRect rectangle;

    /**
     * @brief Default constructor.
     */
    Collider() = default;

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the Collider component.
     */
    std::string getType() const override { return "Collider"; }
};

/**
 * @brief Component for sorting colliders by type.
 *        Inherits from the IComponent interface.
 */
struct ColliderSort : public IComponent {
    ColliderType type;

    /**
     * @brief Default constructor.
     */
    ColliderSort() = default;

    /**
     * @brief Constructor to set the ColliderSort type.
     * @param type The type of the collider used for sorting.
     */
    ColliderSort(ColliderType type) : type(type) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the ColliderSort component.
     */
    std::string getType() const override { return "ColliderSort"; }
};

/**
 * @brief Component for handling input control.
 *        Inherits from the IComponent interface.
 */
struct InputControl : public IComponent {
    std::vector<sf::Event> commands;
    sf::Keyboard::Key lastKeyPressed;
    bool isKeyPressed = false;

    /**
     * @brief Default constructor.
     */
    InputControl() = default;

    /**
     * @brief Constructor to set the input commands.
     * @param command The list of input commands.
     */
    InputControl(std::vector<sf::Event> command) : commands(command) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the InputControl component.
     */
    std::string getType() const override { return "InputControl"; }
};

/**
 * @brief Component representing additional properties for a ship entity.
 *        Inherits from the IComponent interface.
 */
struct ShipAnnex : public IComponent {
    float deltaLastBulletShot;
    float timeBetweenBulletShot;

    /**
     * @brief Default constructor.
     */
    ShipAnnex() = default;

    /**
     * @brief Constructor to set the time interval between bullet shots.
     * @param timeBetweenBulletShot The time interval between consecutive bullet shots.
     */
    ShipAnnex(float timeBetweenBulletShot)
        : deltaLastBulletShot(0), timeBetweenBulletShot(timeBetweenBulletShot) {
    }

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the ShipAnnex component.
     */
    std::string getType() const override { return "ShipAnnex"; }
};

/**
 * @brief Component representing the time elapsed between frames.
 *        Inherits from the IComponent interface.
 */
struct DeltaTime : public IComponent {
    float value;

    /**
     * @brief Default constructor.
     */
    DeltaTime() = default;

    /**
     * @brief Constructor to set the value representing the time elapsed between frames.
     * @param value The time elapsed between frames.
     */
    DeltaTime(float value) : value(value) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the DeltaTime component.
     */
    std::string getType() const override { return "DeltaTime"; }
};

/**
 * @brief Component representing enemy spawn timing.
 *        Inherits from the IComponent interface.
 */
struct EnnemySpawn : public IComponent {
    float timeBetweenEnnemySpawn;
    float deltaLastEnnemySpawn;

    /**
     * @brief Default constructor.
     */
    EnnemySpawn() = default;

    /**
     * @brief Constructor to set the time interval between enemy spawns.
     * @param timeBetweenEnnemySpawn The time interval between enemy spawns.
     */
    EnnemySpawn(float timeBetweenEnnemySpawn)
        : deltaLastEnnemySpawn(0),
          timeBetweenEnnemySpawn(timeBetweenEnnemySpawn) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the EnnemySpawn component.
     */
    std::string getType() const override { return "EnnemySpawn"; }
};

/**
 * @brief Component representing asteroid spawn timing.
 *        Inherits from the IComponent interface.
 */
struct AsteroidSpawn : public IComponent {
    float timeBetweenAsteroidSpawn;
    float deltaLastAsteroidSpawn;

    /**
     * @brief Default constructor.
     */
    AsteroidSpawn() = default;

    /**
     * @brief Constructor to set the time interval between asteroid spawns.
     * @param timeBetweenAsteroidSpawn The time interval between asteroid spawns.
     */
    AsteroidSpawn(float timeBetweenAsteroidSpawn)
        : deltaLastAsteroidSpawn(0),
          timeBetweenAsteroidSpawn(timeBetweenAsteroidSpawn) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the AsteroidSpawn component.
     */
    std::string getType() const override { return "AsteroidSpawn"; }
};

/**
 * @brief Component representing an animation.
 *        Inherits from the IComponent interface.
 */
struct Animation : public IComponent {
    std::vector<sf::Texture> frames;
    sf::IntRect rect;
    float frameDuration;
    int currentFrameIndex;
    float elapsedTime;
    bool looping;
    ModeAnimation mode;

    /**
     * @brief Default constructor.
     */
    Animation() = default;

    /**
     * @brief Constructor to initialize animation parameters.
     * @param frames Textures representing animation frames.
     * @param rect IntRect defining the texture area for the current frame.
     * @param frameDuration Duration (in seconds) for each frame.
     * @param looping Indicates whether the animation should loop.
     * @param mode Mode of animation (e.g., Play, Pause).
     */
    Animation(const std::vector<sf::Texture> &frames, const sf::IntRect rect,
              float frameDuration, bool looping, ModeAnimation mode)
        : frames(frames), rect(rect), frameDuration(frameDuration),
          currentFrameIndex(0), elapsedTime(0.0f), looping(looping),
          mode(mode) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the Animation component.
     */
    std::string getType() const override { return "Animation"; }
};

/**
 * @brief Component representing a projectile.
 *        Inherits from the IComponent interface.
 */
struct Projectile : public IComponent {
    int damage;

    /**
     * @brief Default constructor.
     */
    Projectile() = default;

    /**
     * @brief Constructor to initialize the projectile's damage.
     * @param damage Amount of damage this projectile deals.
     */
    Projectile(int damage) : damage(damage) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the Projectile component.
     */
    std::string getType() const override { return "Projectile"; }
};

/**
 * @brief Component representing audio data.
 *        Inherits from the IComponent interface.
 */
struct Audio : public IComponent {
    std::map<std::string, sf::Sound> sounds;

    /**
     * @brief Default constructor.
     */
    Audio() = default;

    /**
     * @brief Constructor to initialize the audio with a map of sound effects.
     * @param sounds Map of named sound effects.
     */
    Audio(const std::map<std::string, sf::Sound> &sounds) : sounds(sounds) {}

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the Audio component.
     */
    std::string getType() const override { return "Audio"; }
};

/**
 * @brief Component representing audio state.
 *        Inherits from the IComponent interface.
 */
struct AudioState : public IComponent {
    bool audioReady = true;

    /**
     * @brief Default constructor.
     */
    AudioState() = default;

    /**
     * @brief Overridden method from IComponent to get the component type.
     * @return String representing the AudioState component.
     */
    std::string getType() const override { return "AudioState"; }
};

/**
 * @brief Component representing network state and ID.
 *        Inherits from the IComponent interface.
 */
struct Network : public IComponent {
    NetworkState state = NetworkState::toCreate;
    float deltaLastNetworkUpdate = 0.0f;
    float timeBetweenNetworkUpdate = 0.05f;
    Network() = default;
    Network(NetworkState state) : state(state) {}
    std::string getType() const override { return "Network"; }
};

struct RenderOrder : public IComponent {
    int order;
    RenderOrder() = default;
    RenderOrder(int order) : order(order) {}
    std::string getType() const override { return "RenderOrder"; }
};

class TextComponent : public IComponent {
public:
    sf::Text textObject;
    std::string text;
    sf::Font font;
    sf::Color color;
    float size;
    TextComponent() = default;
    TextComponent(const std::string &text, sf::Font &font, float size, const sf::Color &color)
            : text(text), color(color), size(size) {
        textObject.setFont(font);
        textObject.setString(text);
        textObject.setCharacterSize(size);
        textObject.setFillColor(color);
    }
    std::string getType() const override { return "TextComponent"; };
};

class ButtonComponent : public IComponent {
public:
    ButtonState state = ButtonState::Normal;
    sf::Vector2f size;
    sf::Color normalColor;
    sf::Color hoveredColor;
    std::string text;
    sf::Font font;
    float sizeText;
    sf::Color colorText;
    ActionButton action;
    ButtonComponent() = default;
    ButtonComponent(const sf::Vector2f &size, const sf::Color &normalColor, const sf::Color &hoveredColor,
                    const std::string &text, const sf::Font &font, float sizeText, const sf::Color &colorText, ActionButton action)
            : size(size), normalColor(normalColor), hoveredColor(hoveredColor), text(text), font(font),
              sizeText(sizeText), colorText(colorText), action(action) {}
    std::string getType() const override { return "ButtonComponent"; };
};

#endif // COMPONENTS_HPP
