/*
** EPITECH PROJECT, 2024
** B-CPP-500-LIL-5-2-rtype-maxence.canler
** File description:
** tools
*/

#include "tools.hpp"

bool pixelPerfectCollision(const sf::Sprite& sprite1, const sf::Sprite& sprite2) {
    sf::FloatRect intersection;
    if (sprite1.getGlobalBounds().intersects(sprite2.getGlobalBounds(),
                                             intersection)) {
        sf::IntRect rect1 = sprite1.getTextureRect();
        sf::IntRect rect2 = sprite2.getTextureRect();

        sf::Image image1 = sprite1.getTexture()->copyToImage();
        sf::Image image2 = sprite2.getTexture()->copyToImage();

        // Parcours de la zone d'intersection
        for (int i = intersection.left;
             i < intersection.left + intersection.width; i++) {
            for (int j = intersection.top;
                 j < intersection.top + intersection.height; j++) {
                // Coordonnées locales dans les images
                sf::Vector2f sprite1Pos =
                    sprite1.getInverseTransform().transformPoint(i, j);
                sf::Vector2f sprite2Pos =
                    sprite2.getInverseTransform().transformPoint(i, j);

                // Vérification des coordonnées dans les rectangles de texture
                if (rect1.contains(sprite1Pos.x, sprite1Pos.y) &&
                    rect2.contains(sprite2Pos.x, sprite2Pos.y)) {
                    // Vérification de l'opacité des pixels
                    if (image1.getPixel(sprite1Pos.x, sprite1Pos.y).a != 0 &&
                        image2.getPixel(sprite2Pos.x, sprite2Pos.y).a != 0) {
                        return true; // Collision détectée
                    }
                }
            }
        }
    }
    return false;
}

// Fonction pour générer une position et une direction aléatoires
SpawnInfo generateAsteroidSpawn(const sf::RenderWindow &window) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 1); // 0 pour haut, 1 pour bas
    std::uniform_real_distribution<float> disX(0, window.getSize().x);

    SpawnInfo spawnInfo;

    if (dis(gen) == 0) { // Haut
        spawnInfo.position =
            sf::Vector2f(disX(gen), -50); // -50 pour être en dehors de l'écran
        spawnInfo.direction = sf::Vector2f(0, 1); // Descend
    } else {                                      // Bas
        spawnInfo.position = sf::Vector2f(disX(gen), window.getSize().y + 50);
        spawnInfo.direction = sf::Vector2f(0, -1); // Monte
    }

    return spawnInfo;
}
