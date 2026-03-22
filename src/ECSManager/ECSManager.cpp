/*
** EPITECH PROJECT, 2023
** B-CPP-500-LIL-5-2-rtype-maxence.canler
** File description:
** ECSManager
*/

#include "ECSManager.hpp"

ECSManager::ECSManager(sf::RenderWindow& win, INetworkInterface* networkInterface)
    : renderContext(win), networkInterface(networkInterface), gen(rd()), dis(1, std::numeric_limits<Entity>::max()) {
}

// GameLoop
void ECSManager::initialize()
{
    collisionSystem.initialize(*this);
}

void ECSManager::update() {
    collisionSystem.update(*this);
    stateSystem.update(*this);
    healthSystem.update(*this);
    audioSysteme.update(*this);
    controlShipSystem.update(*this);
    movementSystem.update(*this);
    animationSystem.update(*this);
    ennemySpawnSystem.update(*this);
    parallaxSystem.update(*this);
    asteroidSpawnSystem.update(*this);
    networkSystem.update(*this);
    animationShipSysteme.update(*this);
    buttonSysteme.update(*this);

}

void ECSManager::handleInput() { controlSystem.handleInput(*this); }

void ECSManager::render() {
    renderSystem.render(*this);
    renderRectanglesSystem.render(*this);
    renderTextSystem.render(*this);
    renderButtonSystem.render(*this);
}

void ECSManager::cleanup() {
    cleanMissileSystem.cleanup(*this);
    cleanAsteroidsSystem.cleanup(*this);
}

// Utilities
RenderContext ECSManager::getContext() { return renderContext; }

RenderSystem ECSManager::getRenderSystem() { return renderSystem; }

MovementSystem ECSManager::getMovementSystem() { return movementSystem; }

ControlSystem ECSManager::getControlSystem() { return controlSystem; }

ControlShipSystem ECSManager::getControlShipSystem() {
    return controlShipSystem;
}

AnimationSystem ECSManager::getAnimationSystem() { return animationSystem; }

ParallaxSystem ECSManager::getParallaxSystem() { return parallaxSystem; }

// Resources
void ECSManager::manageResources(const Resource &resource,
                                 ResourceAction action) {
    switch (resource.type) {
    case ResourceType::Texture:
        if (action == ResourceAction::Load) {
            sf::Texture texture;
            if (!texture.loadFromFile(resource.name)) {
                std::cerr << "Error loading texture: " << resource.name
                          << std::endl;
            }
            textures[resource.name] = texture;
        } else if (action == ResourceAction::Unload) {
            textures.erase(resource.name);
        }
        break;
    case ResourceType::Sound:
        if (action == ResourceAction::Load) {
            sf::SoundBuffer buffer;
            if (!buffer.loadFromFile(resource.name)) {
                std::cerr << "Error loading sound: " << resource.name
                          << std::endl;
            }
            sounds[resource.name] = buffer;
        } else if (action == ResourceAction::Unload) {
            sounds.erase(resource.name);
        }
        break;
    case ResourceType::Font:
        if (action == ResourceAction::Load) {
            sf::Font font;
            if (!font.loadFromFile(resource.name)) {
                std::cerr << "Error loading font: " << resource.name
                          << std::endl;
            }
            fonts[resource.name] = font;
        } else if (action == ResourceAction::Unload) {
            fonts.erase(resource.name);
        }
        break;
    default:
        break;
    }
}

sf::Texture &ECSManager::getTexture(const std::string &name) {
    return textures[name];
}

sf::SoundBuffer &ECSManager::getSound(const std::string &name) {
    return sounds[name];
}

sf::Font &ECSManager::getFont(const std::string &name) {
    return fonts[name];
}

// RegistryManager
void ECSManager::addComponent(const Entity &entity, IComponent *component) {
    if (entityComponents.find(entity) != entityComponents.end()) {
        entityComponents[entity].push_back(component);
    }
}

Entity ECSManager::createEntity(std::uint32_t requestedId) {
    Entity newEntity;

    if (requestedId == 0) {
        // Générer un ID aléatoire si aucun ID n'est spécifié
        do {
            newEntity = dis(gen);
        } while (usedEntityIds.find(newEntity) != usedEntityIds.end());
    } else {
        // Utiliser l'ID spécifié
        if (usedEntityIds.find(requestedId) != usedEntityIds.end()) {
            // L'ID spécifié est déjà utilisé
            // Gérer l'erreur ou générer un nouvel ID aléatoire
            // Par exemple, retourner 0 ou une valeur spéciale pour indiquer l'échec
            return 0;
        }
        newEntity = requestedId;
    }

    usedEntityIds.insert(newEntity);
    entityComponents[newEntity] = std::vector<IComponent *>();
    return newEntity;
}

void ECSManager::onEntityCreatedPlayer(float x, float y, std::uint32_t id)
{
    Entity newEntity6 = createEntity(id);
    addComponent(newEntity6, new TypeTag(
        EntityType::Player
    ));
    addComponent(newEntity6, new Position(
        x, y
    ));
    addComponent(newEntity6, new Velocity(
        0, 0
    ));
    addComponent(newEntity6, new Health(
        2000
    ));
    addComponent(newEntity6, new DeltaTime(
        0
    ));
    addComponent(newEntity6, new ShipAnnex(
        0.3
    ));
    addComponent(newEntity6, new Sprite(
        sf::Sprite(getTexture("./src/assets/player/player1.png")),
        sf::Vector2f(3.5, 3.5),
        sf::IntRect(-1, -1, 1, 1)
    ));
    addComponent(newEntity6, new Animation(
        { getTexture("./src/assets/player/player1.png"), getTexture("./src/assets/player/player2.png"), getTexture("./src/assets/player/player3.png") },
        {},
        0,
        true,
        ModeAnimation::Frames
    ));
    addComponent(newEntity6, new Collider());
    addComponent(newEntity6, new ColliderSort(
        ColliderType::Player
    ));
    addComponent(newEntity6, new State(
        StateType::Alive,
        ExplosionType::Big
    ));
    addComponent(newEntity6, new Audio(
        {{"explosion", sf::Sound(getSound("./src/assets/fx/explosion.ogg"))}, {"shoot", sf::Sound(getSound("./src/assets/fx/shot-1.ogg"))}}
    ));
    addComponent(newEntity6, new AudioState());
    addComponent(newEntity6, new RenderOrder(10));
}

void ECSManager::onEntityCreatedFlash(float x, float y, std::uint32_t id)
{
    Entity newEntity = createEntity(id);
    addComponent(
        newEntity,
        new Sprite(sf::Sprite(getTexture("./src/assets/shoots/flash.png")),
                   sf::Vector2f(3.5, 3.5), sf::IntRect(-1, -1, 1, 1)));
    addComponent(newEntity,
                 new Animation({getTexture("./src/assets/shoots/flash.png")},
                               {}, 0.035f, false, ModeAnimation::Frames));
    addComponent(newEntity, new Position(x, y));
    addComponent(newEntity, new DeltaTime(0));
    addComponent(newEntity, new State(StateType::Alive, ExplosionType::None));
    addComponent(newEntity, new RenderOrder(11));

}

void ECSManager::onEntityCreatedMissile(float x, float y, std::uint32_t id)
{
    Entity newEntity = createEntity(id);
    addComponent(newEntity, new TypeTag(
        EntityType::Missile
        ));
    addComponent(newEntity, new Projectile(
        25
    ));
    addComponent(newEntity, new Position(
        x, y
    ));
    addComponent(newEntity, new Velocity(
        450, 0
    ));
    addComponent(newEntity, new DeltaTime(
        0
    ));
    addComponent(newEntity, new Sprite(
        sf::Sprite(getTexture("./src/assets/shoots/shoot1.png")),
        sf::Vector2f(3.5, 3.5),
        sf::IntRect(-1, -1, 1, 1)
    ));
    addComponent(newEntity, new Animation(
        { getTexture("./src/assets/shoots/shoot1.png"), getTexture("./src/assets/shoots/shoot2.png") },
        {},
        0.1f,
        true,
        ModeAnimation::Frames
    ));
    addComponent(newEntity, new Collider());
    addComponent(newEntity, new ColliderSort(
        ColliderType::Missile
    ));
    addComponent(newEntity, new State(
        StateType::Alive,
        ExplosionType::Small
    ));
    addComponent(newEntity, new RenderOrder(12));
}

void ECSManager::onEntityCreatedEnemy(float x, float y, std::uint32_t id)
{
    Entity newEntity = createEntity(id);
    addComponent(newEntity, new TypeTag(
        EntityType::Ennemy
    ));
    addComponent(newEntity, new Position(
        x, y
    ));
    addComponent(newEntity, new Velocity(
        -200, 0
    ));
    addComponent(newEntity, new Health(
        25
    ));
    addComponent(newEntity, new DeltaTime(
        0
    ));
    addComponent(newEntity, new Sprite(
        sf::Sprite(getTexture("./src/assets/enemy/enemy1.png")),
        sf::Vector2f(3.5, 3.5),
        sf::IntRect(-1, -1, 1, 1)
    ));
    addComponent(newEntity, new Animation(
        { getTexture("./src/assets/enemy/enemy1.png"), getTexture("./src/assets/enemy/enemy2.png"), getTexture("./src/assets/enemy/enemy3.png"), getTexture("./src/assets/enemy/enemy4.png"), getTexture("./src/assets/enemy/enemy5.png") },
        {},
        0.08f,
        true,
        ModeAnimation::Frames
    ));
    addComponent(newEntity, new Collider());
    addComponent(newEntity, new ColliderSort(
        ColliderType::Ship
    ));
    addComponent(newEntity, new State(
        StateType::Alive,
        ExplosionType::Big
    ));
    addComponent(newEntity, new RenderOrder(13));
    
}

void ECSManager::onEntityCreatedAsteroid(float x, float y, float dx, float dy, std::uint32_t id)
{
    Entity asteroid = createEntity();
    addComponent(asteroid, new Position(
        x, y
    ));
    addComponent(asteroid, new Velocity(
        dx, dy
    ));
    addComponent(asteroid, new DeltaTime(
        0
    ));
    addComponent(asteroid, new Health(
        75
    ));
    addComponent(asteroid, new Sprite(
        sf::Sprite(getTexture("./src/assets/asteroids/asteroid.png")),
        sf::Vector2f(3.5, 3.5),
        sf::IntRect(0, 0, 32, 32),
        1
    ));
    addComponent(asteroid, new Collider());
    addComponent(asteroid, new ColliderSort(
        ColliderType::Asteroid
    ));
    addComponent(asteroid, new State(
        StateType::Alive,
        ExplosionType::Big
    ));
    addComponent(asteroid, new RenderOrder(14));
}

void ECSManager::onEntityCreatedSmallAsteroid(float x, float y, float dx, float dy, std::uint32_t id)
{
    Entity newEntity = createEntity();
    addComponent(newEntity, new Position(
        x, y
    ));
    addComponent(newEntity, new Velocity(
        dx, dy
    ));
    addComponent(newEntity, new DeltaTime(
        0
    ));
    addComponent(newEntity, new Health(
        25
    ));
    addComponent(newEntity, new Sprite(
        sf::Sprite(getTexture("./src/assets/asteroids/asteroid-small.png")),
        sf::Vector2f(3.5, 3.5),
        sf::IntRect(-1, -1, 1, 1),
        1
    ));
    addComponent(newEntity, new Collider());
    addComponent(newEntity, new ColliderSort(
        ColliderType::SmallAsteroid
    ));
    addComponent(newEntity, new State(
        StateType::Alive,
        ExplosionType::Big
    ));
    addComponent(newEntity, new Network());
    addComponent(newEntity, new RenderOrder(21));
}

void ECSManager::onEntityUpdatedPlayer(float x, float y, std::uint32_t id)
{
    auto components = getComponents(id);
    for (auto& component : components) {
        if (auto velocity = dynamic_cast<Velocity*>(component)) {
            velocity->dx = x;
            velocity->dy = y;
        }
    }
}

void ECSManager::onEntityUpdated(float x, float y, std::uint32_t id)
{
    auto components = getComponents(id);
    for (auto& component : components) {
        if (auto position = dynamic_cast<Position*>(component)) {
            position->x = x;
            position->y = y;
        }
    }
}

void ECSManager::addPlayer(const sf::Vector2f& position)
{
    Entity newEntity6 = createEntity();
    addComponent(newEntity6, new TypeTag(
        EntityType::Player
    ));
    addComponent(newEntity6, new Position(
        100, 100
    ));
    addComponent(newEntity6, new Velocity(
        0, 0
    ));
    addComponent(newEntity6, new InputControl());
    addComponent(newEntity6, new Health(
        2000
    ));
    addComponent(newEntity6, new DeltaTime(
        0
    ));
    addComponent(newEntity6, new ShipAnnex(
        0.3
    ));
    addComponent(newEntity6, new Sprite(
        sf::Sprite(getTexture("./src/assets/player/player1.png")),
        sf::Vector2f(3.5, 3.5),
        sf::IntRect(-1, -1, 1, 1)
    ));
    addComponent(newEntity6, new Animation(
        { getTexture("./src/assets/player/player1.png"), getTexture("./src/assets/player/player2.png"), getTexture("./src/assets/player/player3.png") },
        {},
        0,
        true,
        ModeAnimation::Frames
    ));
    addComponent(newEntity6, new Collider());
    addComponent(newEntity6, new ColliderSort(
        ColliderType::Player
    ));
    addComponent(newEntity6, new State(
        StateType::Alive,
        ExplosionType::Big
    ));
    addComponent(newEntity6, new Audio(
        {{"explosion", sf::Sound(getSound("./src/assets/fx/explosion.ogg"))}, {"shoot", sf::Sound(getSound("./src/assets/fx/shot-1.ogg"))}}
    ));
    addComponent(newEntity6, new AudioState());
    addComponent(newEntity6, new Network(NetworkState::None));
    addComponent(newEntity6, new RenderOrder(10));
}

void ECSManager::addParallax(const std::string& name, const sf::Vector2f& position, int order)
{
    auto dimension = getContext().window.getSize();
    auto dimensionImage = getTexture(name).getSize();
    float scale = std::max(static_cast<float>(dimension.x) / dimensionImage.x,
                           static_cast<float>(dimension.y) / dimensionImage.y);
    Entity newEntity = createEntity();
    addComponent(newEntity, new TypeTag(EntityType::Parallax));
    addComponent(newEntity, new Position(position.x, position.y));
    addComponent(newEntity, new Velocity(-50, 0));
    addComponent(newEntity, new DeltaTime(0));
    addComponent(newEntity, new Sprite(sf::Sprite(getTexture(name)),
                                       sf::Vector2f(scale, scale),
                                       sf::IntRect(-1, -1, 1, 1)));
    addComponent(newEntity, new RenderOrder(order));
}

void ECSManager::addMissile(const sf::Vector2f &position) {
    auto dimenstion = getTexture("./src/assets/shoots/shoot1.png").getSize();
    Entity newEntity = createEntity();
    addComponent(newEntity, new TypeTag(
        EntityType::Missile
        ));
    addComponent(newEntity, new Projectile(
        25
    ));
    addComponent(newEntity, new Position(
        position.x + dimenstion.x, position.y
    ));
    addComponent(newEntity, new Velocity(
        450, 0
    ));
    addComponent(newEntity, new DeltaTime(
        0
    ));
    addComponent(newEntity, new Sprite(
        sf::Sprite(getTexture("./src/assets/shoots/shoot1.png")),
        sf::Vector2f(3.5, 3.5),
        sf::IntRect(-1, -1, 1, 1)
    ));
    addComponent(newEntity, new Animation(
        { getTexture("./src/assets/shoots/shoot1.png"), getTexture("./src/assets/shoots/shoot2.png") },
        {},
        0.1f,
        true,
        ModeAnimation::Frames
    ));
    addComponent(newEntity, new Collider());
    addComponent(newEntity, new ColliderSort(
        ColliderType::Missile
    ));
    addComponent(newEntity, new State(
        StateType::Alive,
        ExplosionType::Small
    ));
    addComponent(newEntity, new Network());
    addComponent(newEntity, new RenderOrder(12));
}

void ECSManager::addFlash(const sf::Vector2f &position) {
    Entity newEntity = createEntity();
    addComponent(newEntity, new TypeTag(
        EntityType::Flash
    ));
    addComponent(
        newEntity,
        new Sprite(sf::Sprite(getTexture("./src/assets/shoots/flash.png")),
                   sf::Vector2f(3.5, 3.5), sf::IntRect(-1, -1, 1, 1)));
    addComponent(newEntity,
                 new Animation({getTexture("./src/assets/shoots/flash.png")},
                               {}, 0.035f, false, ModeAnimation::Frames));
    addComponent(newEntity, new Position(position.x, position.y));
    addComponent(newEntity, new DeltaTime(0));
    addComponent(newEntity, new State(StateType::Alive, ExplosionType::None));
    addComponent(newEntity, new Network());
    addComponent(newEntity, new RenderOrder(11));
}

void ECSManager::addEnnemy(const sf::Vector2f &position) {
    Entity newEntity = createEntity();
    addComponent(newEntity, new TypeTag(
        EntityType::Ennemy
    ));
    addComponent(newEntity, new Position(
        position.x, position.y
    ));
    addComponent(newEntity, new Velocity(
        -200, 0
    ));
    addComponent(newEntity, new Health(
        25
    ));
    addComponent(newEntity, new DeltaTime(
        0
    ));
    addComponent(newEntity, new Sprite(
        sf::Sprite(getTexture("./src/assets/enemy/enemy1.png")),
        sf::Vector2f(3.5, 3.5),
        sf::IntRect(-1, -1, 1, 1)
    ));
    addComponent(newEntity, new Animation(
        { getTexture("./src/assets/enemy/enemy1.png"), getTexture("./src/assets/enemy/enemy2.png"), getTexture("./src/assets/enemy/enemy3.png"), getTexture("./src/assets/enemy/enemy4.png"), getTexture("./src/assets/enemy/enemy5.png") },
        {},
        0.08f,
        true,
        ModeAnimation::Frames
    ));
    addComponent(newEntity, new Collider());
    addComponent(newEntity, new ColliderSort(
        ColliderType::Ship
    ));
    addComponent(newEntity, new State(
        StateType::Alive,
        ExplosionType::Big
    ));
    addComponent(newEntity, new Network());
    addComponent(newEntity, new RenderOrder(9));
}

void ECSManager::deleteEntity(const Entity &entity) {
    entityComponents.erase(entity);
}

void ECSManager::removeComponents(const Entity &entity,
                                  const ComponentFilter &filter) {
    auto &components = entityComponents[entity];

    for (auto it = components.rbegin(); it != components.rend();) {
        bool shouldRemove = false;
        IComponent *component = *it;

        // Vérifier chaque type de composant dans le filtre
        if ((filter.hasTag && dynamic_cast<TypeTag *>(component)) ||
            (filter.requiresPosition && dynamic_cast<Position *>(component)) ||
            (filter.requiresVelocity && dynamic_cast<Velocity *>(component)) ||
            (filter.requiresDeltaTime && dynamic_cast<DeltaTime *>(component)) ||
            (filter.requiresSprite && dynamic_cast<Sprite *>(component)) ||
            (filter.requireAnimation && dynamic_cast<Animation *>(component)) ||
            (filter.requireHealth && dynamic_cast<Health *>(component)) ||
            (filter.requireCollider && dynamic_cast<Collider *>(component)) ||
            (filter.requireColliderSort && dynamic_cast<ColliderSort *>(component)) ||
            (filter.requireRectangleShape && dynamic_cast<RectangleShape *>(component)) ||
            (filter.requireEnnemySpawn && dynamic_cast<EnnemySpawn *>(component)) ||
            (filter.requireAsteroidSpawn && dynamic_cast<AsteroidSpawn *>(component)) ||
            (filter.requireState && dynamic_cast<State *>(component)) ||
            (filter.requireProjectile && dynamic_cast<Projectile *>(component)) ||
            (filter.requireShipAnnex && dynamic_cast<ShipAnnex *>(component)) ||
            (filter.requireInput && dynamic_cast<InputControl *>(component)) ||
            (filter.requireAudio && dynamic_cast<Audio *>(component)) ||
            (filter.requireNetwork && dynamic_cast<Network *>(component)) ||
            (filter.requireRenderOrder && dynamic_cast<RenderOrder *>(component))) {
                shouldRemove = true;
        }

        if (shouldRemove) {
            delete component;
            it = std::vector<IComponent *>::reverse_iterator(
                components.erase(std::next(it).base()));
        } else {
            ++it;
        }
    }
}

std::vector<Entity> ECSManager::getEntitiesWithComponents(const ComponentFilter &filter) {
    std::vector<Entity> filteredEntities;

    for (const auto &[entity, components] : entityComponents) {
        bool matchesFilter = true;
        bool hasTag = false, hasPosition = false, hasVelocity = false, hasDeltaTime = false;
        bool hasSprite = false, hasAnimation = false, hasHealth = false;
        bool hasCollider = false, hasRectangleShape = false, hasEnnemySpawn = false;
        bool hasState = false, hasAsteroidSpawn = false, hasColliderSort = false;
        bool hasProjectile = false, hasShipAnnex = false, hasInput = false, hasAudio = false;
        bool hasNetwork = false, hasRenderOrder = false, hasTextComponent = false;

        for (const auto& component : components) {
            if (auto tagComp = dynamic_cast<TypeTag*>(component)) {
                hasTag = (tagComp->type == filter.type);
            }
            else if (dynamic_cast<Position*>(component)) hasPosition = true;
            else if (dynamic_cast<Velocity*>(component)) hasVelocity = true;
            else if (dynamic_cast<DeltaTime*>(component)) hasDeltaTime = true;
            else if (dynamic_cast<Sprite*>(component)) hasSprite = true;
            else if (dynamic_cast<Animation*>(component)) hasAnimation = true;
            else if (dynamic_cast<Health*>(component)) hasHealth = true;
            else if (dynamic_cast<Collider*>(component)) hasCollider = true;
            else if (dynamic_cast<RectangleShape*>(component)) hasRectangleShape = true;
            else if (dynamic_cast<EnnemySpawn*>(component)) hasEnnemySpawn = true;
            else if (dynamic_cast<State*>(component)) hasState = true;
            else if (dynamic_cast<AsteroidSpawn*>(component)) hasAsteroidSpawn = true;
            else if (dynamic_cast<ColliderSort*>(component)) hasColliderSort = true;
            else if (dynamic_cast<Projectile*>(component)) hasProjectile = true;
            else if (dynamic_cast<ShipAnnex*>(component)) hasShipAnnex = true;
            else if (dynamic_cast<InputControl*>(component)) hasInput = true;
            else if (dynamic_cast<Audio*>(component)) hasAudio = true;
            else if (dynamic_cast<Network*>(component)) hasNetwork = true;
            else if (dynamic_cast<RenderOrder*>(component)) hasRenderOrder = true;
            else if (dynamic_cast<TextComponent*>(component)) hasTextComponent = true;
        }

        if (filter.hasTag && !hasTag) matchesFilter = false;
        if (filter.requiresPosition && !hasPosition) matchesFilter = false;
        if (filter.requiresVelocity && !hasVelocity) matchesFilter = false;
        if (filter.requiresDeltaTime && !hasDeltaTime) matchesFilter = false;
        if (filter.requiresSprite && !hasSprite) matchesFilter = false;
        if (filter.requireAnimation && !hasAnimation) matchesFilter = false;
        if (filter.requireHealth && !hasHealth) matchesFilter = false;
        if (filter.requireCollider && !hasCollider) matchesFilter = false;
        if (filter.requireRectangleShape && !hasRectangleShape) matchesFilter = false;
        if (filter.requireEnnemySpawn && !hasEnnemySpawn) matchesFilter = false;
        if (filter.requireState && !hasState) matchesFilter = false;
        if (filter.requireAsteroidSpawn && !hasAsteroidSpawn) matchesFilter = false;
        if (filter.requireColliderSort && !hasColliderSort) matchesFilter = false;
        if (filter.requireProjectile && !hasProjectile) matchesFilter = false;
        if (filter.requireShipAnnex && !hasShipAnnex) matchesFilter = false;
        if (filter.requireInput && !hasInput) matchesFilter = false;
        if (filter.requireAudio && !hasAudio) matchesFilter = false;
        if (filter.requireNetwork && !hasNetwork) matchesFilter = false;
        if (filter.requireRenderOrder && !hasRenderOrder) matchesFilter = false;
        if (filter.requireTextComponent && !hasTextComponent) matchesFilter = false;
  
        if (matchesFilter) {
            filteredEntities.push_back(entity);
        }
    }
    return filteredEntities;
}

std::vector<IComponent *> ECSManager::getComponents(const Entity &entity) {
    return entityComponents[entity];
}

IComponent *ECSManager::getComponent(const Entity &entity,
                                     const ComponentType &type) {
    for (auto &component : entityComponents[entity]) {
        if (type == ComponentType::TypeTag) {
            if (auto tagComp = dynamic_cast<TypeTag *>(component)) {
                return component;
            }
        } else if (type == ComponentType::Position) {
            if (dynamic_cast<Position *>(component)) {
                return component;
            }
        } else if (type == ComponentType::Velocity) {
            if (dynamic_cast<Velocity *>(component)) {
                return component;
            }
        } else if (type == ComponentType::DeltaTime) {
            if (dynamic_cast<DeltaTime *>(component)) {
                return component;
            }
        } else if (type == ComponentType::Sprite) {
            if (dynamic_cast<Sprite *>(component)) {
                return component;
            }
        } else if (type == ComponentType::Animation) {
            if (dynamic_cast<Animation *>(component)) {
                return component;
            }
        } else if (type == ComponentType::Health) {
            if (dynamic_cast<Health *>(component)) {
                return component;
            }
        } else if (type == ComponentType::Collider) {
            if (dynamic_cast<Collider *>(component)) {
                return component;
            }
        } else if (type == ComponentType::RectangleShape) {
            if (dynamic_cast<RectangleShape *>(component)) {
                return component;
            }
        } else if (type == ComponentType::EnnemySpawn) {
            if (dynamic_cast<EnnemySpawn *>(component)) {
                return component;
            }
        } else if (type == ComponentType::AsteroidSpawn) {
            if (dynamic_cast<AsteroidSpawn *>(component)) {
                return component;
            }
        } else if (type == ComponentType::State) {
            if (dynamic_cast<State *>(component)) {
                return component;
            }
        } else if (type == ComponentType::ColliderSort) {
            if (dynamic_cast<ColliderSort *>(component)) {
                return component;
            }
        } else if (type == ComponentType::Projectile) {
            if (dynamic_cast<Projectile *>(component)) {
                return component;
            }
        } else if (type == ComponentType::ShipAnnex) {
            if (dynamic_cast<ShipAnnex *>(component)) {
                return component;
            }
        } else if (type == ComponentType::InputControl) {
            if (dynamic_cast<InputControl *>(component)) {
                return component;
            }
        } else if (type == ComponentType::Audio) {
            if (dynamic_cast<Audio *>(component)) {
                return component;
            }
        } else if (type == ComponentType::AudioState) {
            if (dynamic_cast<AudioState *>(component)) {
                return component;
            }
        } else if (type == ComponentType::Network) {
            if (dynamic_cast<Network*>(component)) {
                return component;
            }
        } else if (type == ComponentType::RenderOrder) {
            if (dynamic_cast<RenderOrder*>(component)) {
                return component;
            }
        } else if (type == ComponentType::TextComponent) {
            if (dynamic_cast<TextComponent*>(component)) {
                return component;
            }
        }
    }
    return nullptr;
}

void ECSManager::clearManager() {
    for (auto &pair : entityComponents) {
        for (IComponent* component : pair.second) {
            delete component;
        }
    }

    entityComponents.clear();
}

std::vector<Entity> ECSManager::getSortedEntities() {
    std::vector<std::pair<Entity, int>> sortedEntities;
    ComponentFilter filter;
    filter.requireRenderOrder = true;
    for (auto &entity : getEntitiesWithComponents(filter)) {
        RenderOrder *renderOrder = dynamic_cast<RenderOrder *>(getComponent(entity, ComponentType::RenderOrder));
        sortedEntities.emplace_back(entity, renderOrder->order);
    }

    std::sort(sortedEntities.begin(), sortedEntities.end(),
              [](const std::pair<Entity, int> &a, const std::pair<Entity, int> &b) {
                  return a.second < b.second;
              });

    std::vector<Entity> sortedEntityList;
    for (auto &pair : sortedEntities) {
        sortedEntityList.push_back(pair.first);
    }

    return sortedEntityList;
}

