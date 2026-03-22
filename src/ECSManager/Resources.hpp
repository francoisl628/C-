#ifndef RESOURCES_HPP
#define RESOURCES_HPP

#include "Enums.hpp"

#include <string>

/**
 * @brief Structure representing a resource in the game.
 *        Resources can be textures, sound files, etc.
 */
struct Resource {
    std::string name;
    ResourceType type;
};

#endif // RESOURCES_HPP
