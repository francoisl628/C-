/*
** EPITECH PROJECT, 2024
** B-CPP-500-LIL-5-2-rtype-maxence.canler
** File description:
** AudioManager
*/

#ifndef AUDIOMANAGER_HPP_
#define AUDIOMANAGER_HPP_

#include <SFML/Audio.hpp>

/**
 * @brief Class to manage and control audio, including background music and sound effects.
 */

class AudioManager {
  public:
    sf::Music backgroundMusic;
    sf::SoundBuffer buffer;
    sf::Sound sound;

    /**
     * @brief Class to manage and control audio, including background music and sound effects.
     */
    void playBackgroundMusic(const std::string &filePath) {
        if (backgroundMusic.openFromFile(filePath)) {
            backgroundMusic.setLoop(true);
            backgroundMusic.play();
        }
    }
    /**
    * @brief Stops the currently playing background music.
    */
    void stopBackgroundMusic() { backgroundMusic.stop(); }
    /**
     * @brief Pauses the currently playing background music.
     */
    void pauseBackgroundMusic() { backgroundMusic.pause(); }
    /**
     * @brief Resumes the paused background music.
     */
    void resumeBackgroundMusic() { backgroundMusic.play(); }
};

#endif /* !AUDIOMANAGER_HPP_ */
