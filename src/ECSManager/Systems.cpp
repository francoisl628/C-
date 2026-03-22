    /*
** EPITECH PROJECT, 2023
** B-CPP-500-LIL-5-2-rtype-maxence.canler
** File description:
** Systeme
*/

#include "Systems.hpp"

#include <cmath>

void MovementSystem::update(ECSManager &manager)
{
    for (const auto &entity : manager.entityComponents) {
        const auto &components = entity.second;

        Position *position = nullptr;
        Velocity *velocity = nullptr;
        DeltaTime *deltaTime = nullptr;

        for (const auto &component : components) {
            if (auto posComp = dynamic_cast<Position *>(component)) {
                position = posComp;
            } else if (auto velComp = dynamic_cast<Velocity *>(component)) {
                velocity = velComp;
            } else if (auto deltaComp = dynamic_cast<DeltaTime *>(component)) {
                deltaTime = deltaComp;
            }
        }
        if (position && velocity && deltaTime) {
            position->x += velocity->dx * deltaTime->value;
            position->y += velocity->dy * deltaTime->value;
        }
    }
}

void RenderSystem::render(ECSManager &manager) {
    ComponentFilter filter;
    filter.requiresSprite = true;
    filter.requiresPosition = true;
    auto sortedEntities = manager.getSortedEntities();
    auto entities = manager.getEntitiesWithComponents(filter);
    for (auto &entity : sortedEntities){
        Position *position = dynamic_cast<Position *>(manager.getComponent(entity, ComponentType::Position));
        Sprite *sprite = dynamic_cast<Sprite *>(manager.getComponent(entity, ComponentType::Sprite));
        if (sprite->rotation != 0) {
            sprite->sprite.setOrigin(
                sprite->sprite.getLocalBounds().width / 2,
                sprite->sprite.getLocalBounds().height / 2);
            sprite->sprite.rotate(sprite->rotation);
        }
        sprite->sprite.setPosition(position->x, position->y);
        sprite->sprite.setScale(sprite->size.x, sprite->size.y);
        if (sprite->rect != sf::IntRect(-1, -1, 1, 1))
            sprite->sprite.setTextureRect(sprite->rect);
        Network* network = dynamic_cast<Network*>(manager.getComponent(entity, ComponentType::Network));
        ShipAnnex* shipAnnex = dynamic_cast<ShipAnnex*>(manager.getComponent(entity, ComponentType::ShipAnnex));
        if (shipAnnex && network) {
            if (network->state == NetworkState::None)
                continue;
        }
        manager.getContext().window.draw(sprite->sprite);
    }
}

void NetworkSystem::update(ECSManager &manager)
{
    ComponentFilter filter;
    filter.requireNetwork = true;
    for (auto& entity : manager.getEntitiesWithComponents(filter)) {
        Network* network = dynamic_cast<Network*>(manager.getComponent(entity, ComponentType::Network));
        TypeTag* tag = dynamic_cast<TypeTag*>(manager.getComponent(entity, ComponentType::TypeTag));
        DeltaTime* deltaTime = dynamic_cast<DeltaTime*>(manager.getComponent(entity, ComponentType::DeltaTime));
        Position* position = dynamic_cast<Position*>(manager.getComponent(entity, ComponentType::Position));
        Velocity* velocity = dynamic_cast<Velocity*>(manager.getComponent(entity, ComponentType::Velocity));
        network->deltaLastNetworkUpdate += deltaTime->value;
        if (network->deltaLastNetworkUpdate >= network->timeBetweenNetworkUpdate) {
            network->deltaLastNetworkUpdate = 0.0f;
            if (network->state == NetworkState::toCreate) {
                if (tag->type == EntityType::Player) {
                    sf::Packet packet;
                    packet = manager.networkInterface->createPlayerPacket(position->x, position->y, static_cast<std::uint32_t>(entity));
                    manager.networkInterface->send(packet);
                    network->state = NetworkState::toUpdate;
                } else if (tag->type == EntityType::Missile) {
                    sf::Packet packet;
                    packet = manager.networkInterface->createMissilePacket(position->x, position->y, static_cast<std::uint32_t>(entity));
                    manager.networkInterface->send(packet);
                    network->state = NetworkState::toUpdate;
                } else if (tag->type == EntityType::Flash) {
                    sf::Packet packet;
                    packet = manager.networkInterface->createFlashPacket(position->x, position->y, static_cast<std::uint32_t>(entity));
                    manager.networkInterface->send(packet);
                    network->state = NetworkState::toUpdate;
                } else if (tag->type == EntityType::Ennemy) {
                    sf::Packet packet;
                    packet = manager.networkInterface->createEnemyPacket(position->x, position->y, static_cast<std::uint32_t>(entity));
                    manager.networkInterface->send(packet);
                    network->state = NetworkState::toUpdate;
                } else if (tag->type == EntityType::Asteroid) {
                    sf::Packet packet;
                    packet = manager.networkInterface->createAsteroidPacket(position->x, position->y, velocity->dx, velocity->dy, static_cast<std::uint32_t>(entity));
                    manager.networkInterface->send(packet);
                    network->state = NetworkState::toUpdate;
                } else if (tag->type == EntityType::SmallAsteroid) {
                    sf::Packet packet;
                    packet = manager.networkInterface->createSmallAsteroidPacket(position->x, position->y, velocity->dx, velocity->dy, static_cast<std::uint32_t>(entity));
                    manager.networkInterface->send(packet);
                    network->state = NetworkState::toUpdate;
                }
            } else if (network->state == NetworkState::toUpdate) {
                if (tag->type == EntityType::Player) {
                    sf::Packet packet;
                    packet = manager.networkInterface->updatePlayerPacket(velocity->dx, velocity->dy, static_cast<std::uint32_t>(entity));
                    manager.networkInterface->send(packet);
                } else if (tag->type == EntityType::Missile) {
                    // sf::Packet packet;
                    // packet = manager.networkInterface->updateMissilePacket(position->x, position->y, static_cast<std::uint32_t>(entity));
                    // manager.networkInterface->send(packet);
                } else if (tag->type == EntityType::Ennemy) {
                    // sf::Packet packet;
                    // packet = manager.networkInterface->updateEnemyPacket(position->x, position->y, static_cast<std::uint32_t>(entity));
                    // manager.networkInterface->send(packet);
                } else if (tag->type == EntityType::Asteroid) {
                    // sf::Packet packet;
                    // packet = manager.networkInterface->updateAsteroidPacket(position->x, position->y, velocity->dx, velocity->dy, static_cast<std::uint32_t>(entity));
                    // manager.networkInterface->send(packet);
                }
            }
        }
    }

}

void AudioSysteme::update(ECSManager& manager) {
    ComponentFilter filter;
    filter.requireAudio = true;
    filter.requireState = true;
    for (auto &entity : manager.getEntitiesWithComponents(filter)) {
        Audio *audio = dynamic_cast<Audio *>(
            manager.getComponent(entity, ComponentType::Audio));
        AudioState *audioState = dynamic_cast<AudioState *>(
            manager.getComponent(entity, ComponentType::AudioState));
        State *state = dynamic_cast<State *>(
            manager.getComponent(entity, ComponentType::State));
        if (audioState->audioReady) {
            audio->sounds["explosion"].play();
            audioState->audioReady = false;
        }
    }

}

void StateSystem::update(ECSManager &manager) {
    ComponentFilter filter;
    filter.requireState = true;
    filter.requiresPosition = true;
    filter.requiresDeltaTime = true;
    for (auto &entity : manager.getEntitiesWithComponents(filter)) {
        State *state = dynamic_cast<State *>(manager.getComponent(entity, ComponentType::State));
        Position *position = dynamic_cast<Position *>(manager.getComponent(entity, ComponentType::Position));
        if (state->state == StateType::Alive)
            continue;
        if (state->state == StateType::Explosion) {
            ComponentFilter filter(true);
            filter.requiresPosition = false;
            filter.requiresDeltaTime = false;
            filter.requireState = false;
            filter.requireRenderOrder = false;
            manager.removeComponents(entity, filter);
            if (state->explosionType == ExplosionType::Small) {
                manager.addComponent(entity, new Sprite(sf::Sprite(manager.getTexture(
                                           "./src/assets/explosion/hit.png")),
                                       sf::Vector2f(3.5, 3.5),
                                       sf::IntRect(0, 0, 16, 16)));
                manager.addComponent(entity,
                                     new Animation({}, {0, 0, 16, 16}, 0.05f,
                                                   false, ModeAnimation::Rect));
                manager.addComponent(
                    entity, new Audio({{"explosion",
                                        sf::Sound(manager.getSound(
                                            "./src/assets/fx/hit.ogg"))}}));
                manager.addComponent(entity, new AudioState());
                state->state = StateType::Explosing;
            } else if (state->explosionType == ExplosionType::Big) {
                manager.addComponent(
                    entity,
                    new Sprite(sf::Sprite(manager.getTexture(
                                   "./src/assets/explosion/explosion.png")),
                               sf::Vector2f(3.5, 3.5),
                               sf::IntRect(32, 0, 32, 32)));
                manager.addComponent(entity,
                                     new Animation({}, {0, 0, 32, 32}, 0.05f,
                                                   false, ModeAnimation::Rect));
                manager.addComponent(
                    entity,
                    new Audio({{"explosion",
                                sf::Sound(manager.getSound(
                                    "./src/assets/fx/explosion.ogg"))}}));
                manager.addComponent(entity, new AudioState());
                state->state = StateType::Explosing;
            }
        } else if (state->state == StateType::Dead) {
            manager.deleteEntity(entity);
        }
    }
}

void RenderRectanglesSystem::render(ECSManager &manager) {
    for (const auto &entity : manager.entityComponents) {
        const auto &components = entity.second;

        Sprite *sprite = nullptr;
        Position *position = nullptr;
        RectangleShape *rectangle = nullptr;

        for (const auto &component : components) {
            if (const auto posComp = dynamic_cast<Position *>(component)) {
                position = posComp;
            } else if (const auto rectComp =
                           dynamic_cast<RectangleShape *>(component)) {
                rectangle = rectComp;
            } else if (const auto sprComp = dynamic_cast<Sprite *>(component)) {
                sprite = sprComp;
            }
        }
        if (position && rectangle && sprite) {
            sf::Transform transform = sprite->sprite.getTransform();
            sf::FloatRect localBounds = sprite->sprite.getLocalBounds();
            sf::ConvexShape convex;
            convex.setPointCount(4);
            convex.setPoint(0, transform.transformPoint(0.f, 0.f));
            convex.setPoint(1,
                            transform.transformPoint(localBounds.width, 0.f));
            convex.setPoint(2, transform.transformPoint(localBounds.width,
                                                        localBounds.height));
            convex.setPoint(3,
                            transform.transformPoint(0.f, localBounds.height));

            // Paramètres visuels pour la hitbox (optionnel)
            convex.setOutlineColor(rectangle->outline);
            convex.setOutlineThickness(rectangle->outlineThickness);
            convex.setFillColor(rectangle->fill);
            // Utiliser le convex shape comme hitboxfloat minX =
            // convex.getPoint(0).x;

            // Calculer les bornes minimales et maximales du sf::ConvexShape
            float minX = convex.getPoint(0).x;
            float maxX = minX;
            float minY = convex.getPoint(0).y;
            float maxY = minY;
            for (size_t i = 1; i < convex.getPointCount(); ++i) {
                sf::Vector2f point = convex.getPoint(i);
                minX = std::min(minX, point.x);
                maxX = std::max(maxX, point.x);
                minY = std::min(minY, point.y);
                maxY = std::max(maxY, point.y);
            }

            sf::FloatRect bounds(minX, minY, maxX - minX, maxY - minY);

            manager.getContext().window.draw(convex);
        }
    }
}

void EnnemySpawnSystem::update(ECSManager &manager) {
    ComponentFilter filter;
    filter.requireEnnemySpawn = true;
    filter.requiresDeltaTime = true;
    for (auto &entity : manager.getEntitiesWithComponents(filter)) {
        EnnemySpawn *ennemySpawn = dynamic_cast<EnnemySpawn *>(
            manager.getComponent(entity, ComponentType::EnnemySpawn));
        DeltaTime *deltaTime = dynamic_cast<DeltaTime *>(
            manager.getComponent(entity, ComponentType::DeltaTime));
        ennemySpawn->deltaLastEnnemySpawn += deltaTime->value;
        if (ennemySpawn->deltaLastEnnemySpawn >=
            ennemySpawn->timeBetweenEnnemySpawn) {
            manager.addEnnemy(
                sf::Vector2f(manager.getContext().window.getSize().x,
                             rand() % manager.getContext().window.getSize().y));
            ennemySpawn->deltaLastEnnemySpawn = 0.0f;
        }
    }
}

void AsteroidSpawnSystem::update(ECSManager &manager) {
    ComponentFilter filter;
    filter.requireAsteroidSpawn = true;
    filter.requiresDeltaTime = true;
    for (auto &entity : manager.getEntitiesWithComponents(filter)) {
        AsteroidSpawn *asteroidSpawn = dynamic_cast<AsteroidSpawn *>(
            manager.getComponent(entity, ComponentType::AsteroidSpawn));
        DeltaTime *deltaTime = dynamic_cast<DeltaTime *>(
            manager.getComponent(entity, ComponentType::DeltaTime));
        asteroidSpawn->deltaLastAsteroidSpawn += deltaTime->value;
        if (asteroidSpawn->deltaLastAsteroidSpawn >=
            asteroidSpawn->timeBetweenAsteroidSpawn) {
            SpawnInfo spawnInfo = generateAsteroidSpawn(manager.getContext().window);
            Entity asteroid = manager.createEntity();
            manager.addComponent(asteroid, new TypeTag(
                EntityType::Asteroid
            ));
            manager.addComponent(asteroid, new Position(
                spawnInfo.position.x, spawnInfo.position.y
            ));
            manager.addComponent(asteroid, new Velocity(
                spawnInfo.direction.x * 100, spawnInfo.direction.y * 100
            ));
            manager.addComponent(asteroid, new DeltaTime(
                0
            ));
            manager.addComponent(asteroid, new Health(
                75
            ));
            manager.addComponent(asteroid, new Sprite(
                sf::Sprite(manager.getTexture("./src/assets/asteroids/asteroid.png")),
                sf::Vector2f(3.5, 3.5),
                sf::IntRect(0, 0, 32, 32),
                1
            ));
            manager.addComponent(asteroid, new Collider());
            manager.addComponent(asteroid, new ColliderSort(
                ColliderType::Asteroid
            ));
            manager.addComponent(asteroid, new State(
                StateType::Alive,
                ExplosionType::Big
            ));
            manager.addComponent(asteroid, new Network());
            manager.addComponent(asteroid, new RenderOrder(20));
            asteroidSpawn->deltaLastAsteroidSpawn = 0.0f;
        }
    }
}

void ControlShipSystem::update(ECSManager &manager) {
    for (const auto &entity : manager.entityComponents) {
        const auto &components = entity.second;

        TypeTag *tag = nullptr;
        InputControl *inputControl = nullptr;

        for (const auto &component : components) {
            if (auto tagComp = dynamic_cast<TypeTag *>(component))
                tag = tagComp;
            else if (auto inputComp = dynamic_cast<InputControl *>(component))
                inputControl = inputComp;
        }
        if (tag && tag->type == EntityType::Player && inputControl &&
            inputControl->commands.size() > 0) {
            for (auto event : inputControl->commands) {
                if (event.type == sf::Event::KeyPressed &&
                    (event.key.code == sf::Keyboard::Key::Space ||
                     event.key.code == sf::Keyboard::Key::Up ||
                     event.key.code == sf::Keyboard::Key::Down ||
                     event.key.code == sf::Keyboard::Key::Left ||
                     event.key.code == sf::Keyboard::Key::Right)) {
                    inputControl->lastKeyPressed = event.key.code;
                    inputControl->isKeyPressed = true;
                }
                if (event.type == sf::Event::KeyReleased) {
                    if (inputControl->lastKeyPressed == event.key.code) {
                        inputControl->isKeyPressed = false;
                    }
                }
            }
        }
    }
}

void ControlSystem::handleInput(ECSManager &manager)
{
    ComponentFilter filter;
    filter.type = EntityType::Player;
    filter.hasTag = true;
    filter.requireInput = true;
    filter.requireNetwork = true;
    for (auto &entity : manager.getEntitiesWithComponents(filter)) {
        ShipAnnex *shipAnnex = dynamic_cast<ShipAnnex *>(
            manager.getComponent(entity, ComponentType::ShipAnnex));
        DeltaTime *delta = dynamic_cast<DeltaTime *>(
            manager.getComponent(entity, ComponentType::DeltaTime));
        InputControl *inputControl = dynamic_cast<InputControl *>(
            manager.getComponent(entity, ComponentType::InputControl));
        Velocity *velocity = dynamic_cast<Velocity *>(
            manager.getComponent(entity, ComponentType::Velocity));
        Sprite *sprite = dynamic_cast<Sprite *>(
            manager.getComponent(entity, ComponentType::Sprite));
        Animation *animation = dynamic_cast<Animation *>(
            manager.getComponent(entity, ComponentType::Animation));
        Position *position = dynamic_cast<Position *>(
            manager.getComponent(entity, ComponentType::Position));
        Audio *audio = dynamic_cast<Audio *>(
            manager.getComponent(entity, ComponentType::Audio));
        Network *network = dynamic_cast<Network *>(
            manager.getComponent(entity, ComponentType::Network));

        shipAnnex->deltaLastBulletShot += delta->value;
        if (inputControl->isKeyPressed) {
            velocity->dx = 0;
            velocity->dy = 0;
            if (inputControl->lastKeyPressed == sf::Keyboard::Key::Up) {
                velocity->dy = -350;
            }
            if (inputControl->lastKeyPressed == sf::Keyboard::Key::Down) {
                velocity->dy = 350;
            }
            if (inputControl->lastKeyPressed == sf::Keyboard::Key::Left) {
                velocity->dx = -350;
            }
            if (inputControl->lastKeyPressed == sf::Keyboard::Key::Right) {
                velocity->dx = 350;
            }
            if (inputControl->lastKeyPressed == sf::Keyboard::Key::Space &&
                shipAnnex->deltaLastBulletShot >=
                    shipAnnex->timeBetweenBulletShot) {
                if (network->state == NetworkState::None) {
                    network->state = NetworkState::toCreate;
                    Entity newEntity7 = manager.createEntity();
                    manager.addComponent(newEntity7, new EnnemySpawn(
                        1
                    ));
                    manager.addComponent(newEntity7, new DeltaTime(
                        0
                    ));
                    Entity newEntity8 = manager.createEntity();
                    manager.addComponent(newEntity8, new AsteroidSpawn(
                        5
                    ));
                    manager.addComponent(newEntity8, new DeltaTime(
                        0
                    ));
                } else {
                    sprite->sprite.setScale(sprite->size.x, sprite->size.y);
                    auto dimension = sprite->sprite.getGlobalBounds();
                    audio->sounds["shoot"].play();
                    manager.addMissile(sf::Vector2f(
                        position->x + (dimension.width + (4 * sprite->size.x)),
                        position->y + (dimension.height / 2) + (sprite->size.y * -2.8)));
                    manager.addFlash(sf::Vector2f(
                        position->x + dimension.width,
                        position->y - ((sprite->size.y * -2.8) / 2)));
                    shipAnnex->deltaLastBulletShot = 0.0f;
                }
            }
        } else {
            velocity->dx = 0;
            velocity->dy = 0;
        }
    }
}

void AnimationSystem::update(ECSManager &manager) {
    ComponentFilter filter;
    filter.requiresSprite = true;
    filter.requireAnimation = true;
    filter.requiresDeltaTime = true;
    filter.requireState = true;
    for (auto &entity : manager.getEntitiesWithComponents(filter)) {
        Sprite *sprite = dynamic_cast<Sprite *>(manager.getComponent(entity, ComponentType::Sprite));
        Animation *animation = dynamic_cast<Animation *>(manager.getComponent(entity, ComponentType::Animation));
        DeltaTime *deltaTime = dynamic_cast<DeltaTime *>(manager.getComponent(entity, ComponentType::DeltaTime));
        State *state = dynamic_cast<State *>(manager.getComponent(entity, ComponentType::State));

        animation->elapsedTime += deltaTime->value;
        if (animation->mode == ModeAnimation::Frames &&
            animation->elapsedTime >= animation->frameDuration) {
            if (animation->frames.size() == 1 && !animation->looping) {
                state->state = StateType::Dead;
                break;
            } else if (animation->frames.size() == 1 &&
                        animation->looping) {
                animation->elapsedTime = 0.0f;
                break;
            }
            animation->elapsedTime = 0.0f;
            animation->currentFrameIndex++;
            if (animation->looping) {
                animation->currentFrameIndex %= animation->frames.size();
            } else if (animation->currentFrameIndex >=
                        animation->frames.size()) {
                state->state = StateType::Dead;
                break;
            }
            sprite->sprite.setTexture(
                animation->frames[animation->currentFrameIndex]);
        } else if (animation->mode == ModeAnimation::Rect &&
                    animation->elapsedTime >= animation->frameDuration) {
            animation->elapsedTime = 0.0f;
            animation->rect.left += animation->rect.width;
            if (animation->looping) {
                if (animation->rect.left >=
                    sprite->sprite.getTexture()->getSize().x) {
                    animation->rect.left = 0;
                }
            } else if (animation->rect.left >=
                        sprite->sprite.getTexture()->getSize().x) {
                state->state = StateType::Dead;
                break;
            }
            sprite->rect = animation->rect;
        }
    }
}

void CleanMissileSystem::cleanup(ECSManager &manager) {
    for (auto &[entity, components] : manager.entityComponents) {
        TypeTag *tag = nullptr;
        Position *position = nullptr;

        for (auto &component : components) {
            if (auto tagComp = dynamic_cast<TypeTag *>(component))
                tag = tagComp;
            else if (auto posComp = dynamic_cast<Position *>(component))
                position = posComp;
        }
        if (tag && tag->type == EntityType::Missile && position) {
            auto dimensions = manager.getContext().window.getSize();
            if (position->x >= static_cast<float>(dimensions.x)) {
                manager.deleteEntity(entity);
                break;
            }
        }
    }
}

void CleanAsteroidsSystem::cleanup(ECSManager &manager) {
    ComponentFilter filter;
    filter.requireColliderSort = true;
    for (auto &entity : manager.getEntitiesWithComponents(filter)) {
        ColliderSort *colliderSort = dynamic_cast<ColliderSort *>(
            manager.getComponent(entity, ComponentType::ColliderSort));
        if (colliderSort->type == ColliderType::Asteroid) {
            Position *position = dynamic_cast<Position *>(
                manager.getComponent(entity, ComponentType::Position));
            if (position->x <= -100 || position->y <= -100 ||
                position->y >= manager.getContext().window.getSize().y + 100 ||
                position->x >= manager.getContext().window.getSize().x + 100) {
                manager.deleteEntity(entity);
            }
        } else if (colliderSort->type == ColliderType::SmallAsteroid) {
            Position *position = dynamic_cast<Position *>(
                manager.getComponent(entity, ComponentType::Position));
            if (position->x <= -100 || position->y <= -100 ||
                position->y >= manager.getContext().window.getSize().y + 100 ||
                position->x >= manager.getContext().window.getSize().x + 100) {
                manager.deleteEntity(entity);
            }
        }
    }
}

void AnimationShipSysteme::update(ECSManager &manager) {
    ComponentFilter filter;
    filter.hasTag = true;
    filter.type = EntityType::Player;
    for (auto &entity : manager.getEntitiesWithComponents(filter)) {
        Animation *animation = dynamic_cast<Animation *>(
            manager.getComponent(entity, ComponentType::Animation));
        Sprite *sprite = dynamic_cast<Sprite *>(
            manager.getComponent(entity, ComponentType::Sprite));
        Velocity *velocity = dynamic_cast<Velocity *>(
            manager.getComponent(entity, ComponentType::Velocity));
        if (animation && velocity && sprite) {
            if (velocity->dy > 0) {
                sprite->sprite.setTexture(animation->frames[1]);
            } else if (velocity->dy < 0) {
                sprite->sprite.setTexture(animation->frames[2]);
            } else {
                sprite->sprite.setTexture(animation->frames[0]);
            }
        }
    }
}

void CollisionSystem::initialize(ECSManager &manager) {
    for (auto &entity : manager.entityComponents) {
        const auto &components = entity.second;
        Position *position = nullptr;
        Collider *collider = nullptr;
        Sprite *sprite = nullptr;

        for (auto &component : components) {
            if (auto posComp = dynamic_cast<Position *>(component))
                position = posComp;
            else if (auto colComp = dynamic_cast<Collider *>(component))
                collider = colComp;
            else if (auto spriteComp = dynamic_cast<Sprite *>(component))
                sprite = spriteComp;
        }
        if (position && collider && sprite) {
            // Calculer les coins transformés
            sf::Transform transform = sprite->sprite.getTransform();
            sf::FloatRect localBounds = sprite->sprite.getLocalBounds();
            sf::ConvexShape convex;
            convex.setPointCount(4);
            convex.setPoint(0, transform.transformPoint(0.f, 0.f));
            convex.setPoint(1,
                            transform.transformPoint(localBounds.width, 0.f));
            convex.setPoint(2, transform.transformPoint(localBounds.width,
                                                        localBounds.height));
            convex.setPoint(3,
                            transform.transformPoint(0.f, localBounds.height));

            // Paramètres visuels pour la hitbox (optionnel)
            convex.setOutlineColor(sf::Color::Red);
            convex.setOutlineThickness(1);
            convex.setFillColor(sf::Color::Transparent);

            // Utiliser le convex shape comme hitboxfloat minX =
            // convex.getPoint(0).x;

            // Calculer les bornes minimales et maximales du sf::ConvexShape
            float minX = convex.getPoint(0).x;
            float maxX = minX;
            float minY = convex.getPoint(0).y;
            float maxY = minY;
            for (size_t i = 1; i < convex.getPointCount(); ++i) {
                sf::Vector2f point = convex.getPoint(i);
                minX = std::min(minX, point.x);
                maxX = std::max(maxX, point.x);
                minY = std::min(minY, point.y);
                maxY = std::max(maxY, point.y);
            }

            sf::FloatRect bounds(minX, minY, maxX - minX, maxY - minY);
            // Utiliser bounds pour votre système de collision si nécessaire
            collider->rectangle = bounds;
            // Dessiner le convex shape pour visualisation (optionnel)
            // manager.getContext().window.draw(convex);
        }
    }
}

void CollisionSystem::update(ECSManager &manager) {
    ComponentFilter filter;
    filter.requireCollider = true;
    filter.requireColliderSort = true;
    filter.requireState = true;
    filter.requiresSprite = true;
    auto entities = manager.getEntitiesWithComponents(filter);
    for (auto &entity : entities) {
        Collider *collider = dynamic_cast<Collider *>(
            manager.getComponent(entity, ComponentType::Collider));
        ColliderSort *colliderSort = dynamic_cast<ColliderSort *>(
            manager.getComponent(entity, ComponentType::ColliderSort));
        State *state = dynamic_cast<State *>(
            manager.getComponent(entity, ComponentType::State));
        Sprite *sprite = dynamic_cast<Sprite *>(
            manager.getComponent(entity, ComponentType::Sprite));
        for (auto &entity2 : entities) {
            if (entity == entity2)
                break;
            Collider *collider2 = dynamic_cast<Collider *>(
                manager.getComponent(entity2, ComponentType::Collider));
            ColliderSort *colliderSort2 = dynamic_cast<ColliderSort *>(
                manager.getComponent(entity2, ComponentType::ColliderSort));
            State *state2 = dynamic_cast<State *>(
                manager.getComponent(entity2, ComponentType::State));
            Sprite *sprite2 = dynamic_cast<Sprite *>(
                manager.getComponent(entity2, ComponentType::Sprite));
            if (collider->rectangle.intersects(collider2->rectangle) &&
                pixelPerfectCollision(sprite->sprite, sprite2->sprite)) {
                if (colliderSort->type == ColliderType::Missile && colliderSort2->type == ColliderType::Ship) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity2, ComponentType::Health));
                    Projectile *projectile = dynamic_cast<Projectile *>(manager.getComponent(entity, ComponentType::Projectile));
                    health->value -= projectile->damage;
                    state->state = StateType::Explosion;
                } else if (colliderSort->type == ColliderType::Ship && colliderSort2->type == ColliderType::Missile) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity, ComponentType::Health));
                    Projectile *projectile = dynamic_cast<Projectile *>(manager.getComponent(entity2, ComponentType::Projectile));
                    health->value -= projectile->damage;
                    state2->state = StateType::Explosion;
                } else if (colliderSort->type == ColliderType::Asteroid && colliderSort2->type == ColliderType::Missile) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity, ComponentType::Health));
                    State *state2 = dynamic_cast<State *>(manager.getComponent(entity2, ComponentType::State));
                    Projectile *projectile2 = dynamic_cast<Projectile *>(manager.getComponent(entity2, ComponentType::Projectile));
                    health->value -= projectile2->damage;
                    state2->state = StateType::Explosion;
                } else if (colliderSort->type == ColliderType::Missile && colliderSort2->type == ColliderType::Asteroid) {
                    Health *health2 = dynamic_cast<Health *>(manager.getComponent(entity2, ComponentType::Health));
                    State *state = dynamic_cast<State *>(manager.getComponent(entity, ComponentType::State));
                    Projectile *projectile = dynamic_cast<Projectile *>(manager.getComponent(entity, ComponentType::Projectile));
                    health2->value -= projectile->damage;
                    state->state = StateType::Explosion;
                } else if (colliderSort->type == ColliderType::Ship && colliderSort2->type == ColliderType::Asteroid) {
                } else if (colliderSort->type == ColliderType::Asteroid && colliderSort2->type == ColliderType::Ship) {
                } else if (colliderSort->type == ColliderType::SmallAsteroid && colliderSort2->type == ColliderType::Ship) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity2, ComponentType::Health));
                    health->value = 0;
                    Health *health2 = dynamic_cast<Health *>(manager.getComponent(entity, ComponentType::Health));
                    health2->value -= 25;
                } else if (colliderSort->type == ColliderType::Ship && colliderSort2->type == ColliderType::SmallAsteroid) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity, ComponentType::Health));
                    health->value -= 25;
                    Health *health2 = dynamic_cast<Health *>(manager.getComponent(entity2, ComponentType::Health));
                    health2->value = 0;
                } else if (colliderSort->type == ColliderType::SmallAsteroid && colliderSort2->type == ColliderType::Missile) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity, ComponentType::Health));
                    Projectile *projectile = dynamic_cast<Projectile *>(manager.getComponent(entity2, ComponentType::Projectile));
                    State *state = dynamic_cast<State *>(manager.getComponent(entity2, ComponentType::State));
                    health->value -= projectile->damage;
                    state->state = StateType::Explosion;
                } else if (colliderSort->type == ColliderType::Missile && colliderSort2->type == ColliderType::SmallAsteroid) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity2, ComponentType::Health));
                    Projectile *projectile = dynamic_cast<Projectile *>(manager.getComponent(entity, ComponentType::Projectile));
                    State *state = dynamic_cast<State *>(manager.getComponent(entity, ComponentType::State));
                    health->value -= projectile->damage;
                    state->state = StateType::Explosion;
                } else if (colliderSort->type == ColliderType::Player && colliderSort2->type == ColliderType::Ship) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity, ComponentType::Health));
                    health->value -= 25;
                    Health *health2 = dynamic_cast<Health *>(manager.getComponent(entity2, ComponentType::Health));
                    health2->value = 0;
                } else if (colliderSort->type == ColliderType::Ship && colliderSort2->type == ColliderType::Player) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity2, ComponentType::Health));
                    health->value = 0;
                    Health *health2 = dynamic_cast<Health *>(manager.getComponent(entity, ComponentType::Health));
                    health2->value -= 25;
                } else if (colliderSort->type == ColliderType::Player && colliderSort2->type == ColliderType::Asteroid) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity, ComponentType::Health));
                    health->value = -100;
                    Health *health2 = dynamic_cast<Health *>(manager.getComponent(entity2, ComponentType::Health));
                    health2->value = 0;
                } else if (colliderSort->type == ColliderType::Asteroid && colliderSort2->type == ColliderType::Player) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity2, ComponentType::Health));
                    health->value = 0;
                    Health *health2 = dynamic_cast<Health *>(manager.getComponent(entity, ComponentType::Health));
                    health2->value = -100;
                } else if (colliderSort->type == ColliderType::Player && colliderSort2->type == ColliderType::SmallAsteroid) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity, ComponentType::Health));
                    health->value -= 25;
                    Health *health2 = dynamic_cast<Health *>(manager.getComponent(entity2, ComponentType::Health));
                    health2->value = 0;
                } else if (colliderSort->type == ColliderType::SmallAsteroid && colliderSort2->type == ColliderType::Player) {
                    Health *health = dynamic_cast<Health *>(manager.getComponent(entity2, ComponentType::Health));
                    health->value = 0;
                    Health *health2 = dynamic_cast<Health *>(manager.getComponent(entity, ComponentType::Health));
                    health2->value -= 25;
                }
            }
        }
    }
}

void ParallaxSystem::update(ECSManager &manager) {
    for (const auto &entity : manager.entityComponents) {
        const auto &components = entity.second;
        TypeTag *tag = nullptr;
        Position *position = nullptr;
        Velocity *velocity = nullptr;
        DeltaTime *deltaTime = nullptr;
        Sprite *sprite = nullptr;

        for (auto &component : components) {
            if (auto tagComp = dynamic_cast<TypeTag *>(component)) {
                tag = tagComp;
            } else if (auto posComp = dynamic_cast<Position *>(component)) {
                position = posComp;
            } else if (auto velComp = dynamic_cast<Velocity *>(component)) {
                velocity = velComp;
            } else if (auto deltaComp = dynamic_cast<DeltaTime *>(component)) {
                deltaTime = deltaComp;
            } else if (auto spriteComp = dynamic_cast<Sprite *>(component)) {
                sprite = spriteComp;
            }
        }
        if (tag && tag->type == EntityType::Parallax && position && velocity &&
            deltaTime && sprite) {
            auto dimensions = manager.getContext().window.getSize();
            if (position->x <= -(static_cast<float>(dimensions.x))) {
                position->x = dimensions.x;
            }
        }
    }
}

void HealthSystem::update(ECSManager &manager) {
    ComponentFilter filter;
    filter.requireHealth = true;
    auto entities = manager.getEntitiesWithComponents(filter);
    for (auto &entity : entities) {
        Health *health = dynamic_cast<Health *>(manager.getComponent(entity, ComponentType::Health));
        ColliderSort *colliderSort = dynamic_cast<ColliderSort *>(manager.getComponent(entity, ComponentType::ColliderSort));
        if (health->value <= 0 && colliderSort->type != ColliderType::Asteroid) {
            State *state = dynamic_cast<State *>(manager.getComponent(entity, ComponentType::State));
            state->state = StateType::Explosion;
        } else if (health->value <= 0 && colliderSort->type == ColliderType::Asteroid) {
            Position *position = dynamic_cast<Position *>(manager.getComponent(entity, ComponentType::Position));
            Velocity *velocity = dynamic_cast<Velocity *>(manager.getComponent(entity, ComponentType::Velocity));
            Entity newEntity = manager.createEntity();
            manager.addComponent(newEntity, new TypeTag(
                EntityType::SmallAsteroid
            ));
            manager.addComponent(newEntity, new Position(
                position->x, position->y
            ));
            manager.addComponent(newEntity, new Velocity(
                velocity->dx, velocity->dy
            ));
            manager.addComponent(newEntity, new DeltaTime(
                0
            ));
            manager.addComponent(newEntity, new Health(
                25
            ));
            manager.addComponent(newEntity, new Sprite(
                sf::Sprite(manager.getTexture("./src/assets/asteroids/asteroid-small.png")),
                sf::Vector2f(3.5, 3.5),
                sf::IntRect(-1, -1, 1, 1),
                1
            ));
            manager.addComponent(newEntity, new Collider());
            manager.addComponent(newEntity, new ColliderSort(
                ColliderType::SmallAsteroid
            ));
            manager.addComponent(newEntity, new State(
                StateType::Alive,
                ExplosionType::Big
            ));
            manager.addComponent(newEntity, new Network());
            manager.addComponent(newEntity, new RenderOrder(20));
            Entity newEntity2 = manager.createEntity();
            manager.addComponent(newEntity2, new TypeTag(
                EntityType::SmallAsteroid
            ));
            manager.addComponent(newEntity2, new Position(
                position->x, position->y
            ));
            manager.addComponent(newEntity2, new Velocity(
                -velocity->dx, -velocity->dy
            ));
            manager.addComponent(newEntity2, new DeltaTime(
                0
            ));
            manager.addComponent(newEntity2, new Health(
                25
            ));
            manager.addComponent(newEntity2, new Sprite(
                sf::Sprite(manager.getTexture("./src/assets/asteroids/asteroid-small.png")),
                sf::Vector2f(3.5, 3.5),
                sf::IntRect(-1, -1, 1, 1),
                1
            ));
            manager.addComponent(newEntity2, new Collider());
            manager.addComponent(newEntity2, new ColliderSort(
                ColliderType::SmallAsteroid
            ));
            manager.addComponent(newEntity2, new State(
                StateType::Alive,
                ExplosionType::Big
            ));
            manager.addComponent(newEntity2, new Network());
            manager.addComponent(newEntity2, new RenderOrder(20));
            manager.deleteEntity(entity);
        }
    }
}

void RenderTextSystem::render(ECSManager &manager) {
    ComponentFilter filter;
    filter.requireTextComponent = true;
    filter.requiresPosition = true;
    for (auto &entity : manager.getEntitiesWithComponents(filter)) {
        TextComponent *text = dynamic_cast<TextComponent *>(manager.getComponent(entity, ComponentType::TextComponent));
        Position *position = dynamic_cast<Position *>(manager.getComponent(entity, ComponentType::Position));
        text->textObject.setPosition(position->x, position->y);
        manager.getContext().window.draw(text->textObject);
    }
}

void RenderButtonSystem::render(ECSManager &manager) {
    for (auto &entity : manager.entityComponents) {
        const auto &components = entity.second;
        ButtonComponent *button = nullptr;
        Position *position = nullptr;

        for (auto &component : components) {
            if (auto buttonComp = dynamic_cast<ButtonComponent *>(component))
                button = buttonComp;
            else if (auto posComp = dynamic_cast<Position *>(component))
                position = posComp;
        }

        if (button && position) {
            sf::Text text(button->text, button->font, button->sizeText);
            text.setFillColor(button->colorText);
            sf::RectangleShape rectangle(sf::Vector2f(button->size.x, button->size.y));
            rectangle.setPosition(position->x, position->y);
            if (button->state == ButtonState::Hovered)
                rectangle.setFillColor(button->hoveredColor);
            else
                rectangle.setFillColor(button->normalColor);
            rectangle.setOutlineThickness(1);
            rectangle.setOutlineColor(sf::Color::Black);
            sf::FloatRect textRect = text.getLocalBounds();
            text.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
            text.setPosition(sf::Vector2f(rectangle.getPosition().x + rectangle.getSize().x/2.0f, rectangle.getPosition().y + rectangle.getSize().y/2.0f));
            manager.getContext().window.draw(rectangle);
            manager.getContext().window.draw(text);
        }
    }
}

void ButtonSysteme::update(ECSManager &manager) {
    for (auto &entity : manager.entityComponents) {
        const auto &components = entity.second;
        ButtonComponent *button = nullptr;
        Position *position = nullptr;
        InputControl *inputControl = nullptr;

        for (auto &component : components) {
            if (auto buttonComp = dynamic_cast<ButtonComponent *>(component))
                button = buttonComp;
            else if (auto posComp = dynamic_cast<Position *>(component))
                position = posComp;
            else if (auto inputComp = dynamic_cast<InputControl *>(component))
                inputControl = inputComp;
        }

        if (button && position && inputControl) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(manager.getContext().window);
            sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
            sf::RectangleShape rectangle(sf::Vector2f(button->size.x, button->size.y));
            rectangle.setPosition(position->x, position->y);
            rectangle.setFillColor(button->normalColor);
            rectangle.setOutlineThickness(1);
            rectangle.setOutlineColor(sf::Color::Black);
            for (auto event : inputControl->commands) {
                if (event.type == sf::Event::MouseButtonPressed &&
                    event.mouseButton.button == sf::Mouse::Left) {
                    if (rectangle.getGlobalBounds().contains(mousePosF)) {
                        button->state = ButtonState::Pressed;
                        if (button->action == ActionButton::SceneSolo)
                            manager.sceneType = SceneType::Solo;
                        else if (button->action == ActionButton::SceneMulti)
                            manager.sceneType = SceneType::Multi;
                    }
                }
                // if (event.type == sf::Event::MouseButtonReleased &&
                //     event.mouseButton.button == sf::Mouse::Left) {
                //     if (rectangle.getGlobalBounds().contains(mousePosF)) {
                //         button->state = ButtonState::Normal;
                //         std::cout << "Button released" << std::endl;
                //     }
                // }
            }
            if (rectangle.getGlobalBounds().contains(mousePosF)) {
                button->state = ButtonState::Hovered;
            } else {
                button->state = ButtonState::Normal;
            }
        }
    }
}