#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#include "Entity.hpp"

#include <SFML/System/Vector2.hpp>
#include <vector>

struct DebugOptions {
    bool showHitboxes;
    bool logPerformance;
    bool visualizePathfinding;
};

struct ComponentFilter {
    EntityType type = EntityType::None;
    bool hasTag;
    bool requiresPosition;
    bool requiresVelocity;
    bool requiresDeltaTime;
    bool requiresSprite;
    bool requireAnimation;
    bool requireHealth;
    bool requireCollider;
    bool requireColliderSort;
    bool requireRectangleShape;
    bool requireEnnemySpawn;
    bool requireAsteroidSpawn;
    bool requireState;
    bool requireProjectile;
    bool requireShipAnnex;
    bool requireInput;
    bool requireAudio;
    bool requireNetwork;
    bool requireRenderOrder;
    bool requireTextComponent;

    explicit ComponentFilter(bool defaultValue = false)
        : hasTag(defaultValue), requiresPosition(defaultValue), requiresVelocity(defaultValue),
          requiresDeltaTime(defaultValue), requiresSprite(defaultValue), requireAnimation(defaultValue),
          requireHealth(defaultValue), requireCollider(defaultValue), requireRectangleShape(defaultValue),
          requireEnnemySpawn(defaultValue), requireAsteroidSpawn(defaultValue), requireState(defaultValue),
          requireColliderSort(defaultValue), requireProjectile(defaultValue), requireShipAnnex(defaultValue),
          requireInput(defaultValue), requireAudio(defaultValue), requireNetwork(defaultValue), requireRenderOrder(defaultValue),
          requireTextComponent(defaultValue) {}
};

#endif // UTILITIES_HPP
