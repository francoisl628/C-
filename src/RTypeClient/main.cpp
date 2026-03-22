#include "../ECSManager/Components.hpp"
#include "../ECSManager/ECSManager.hpp"
#include "../ECSManager/Entity.hpp"
#include "../ECSManager/Enums.hpp"
#include "../ECSManager/Resources.hpp"
#include "../ECSManager/Systems.hpp"
#include "../ECSManager/Utilities.hpp"
#include "AudioManager.hpp"
#include "Game.hpp"
#include "include/UDPClient.hpp"

int main(int argc, char* argv[]) {
    sf::RenderWindow window(sf::VideoMode(1280, 720), "R-Type");
    window.setFramerateLimit(120);
    UDPClient client;
    ECSManager manager(window, &client);
    Game game(manager);
    client.setNetworkListener(&manager);
    client.run();
    AudioManager audioManager;
    audioManager.playBackgroundMusic("./src/assets/music/space-asteroids.ogg");
    game.loadResources();

    sf::Event event;
    sf::Clock clock;
    while (game.manager.getContext().window.isOpen()) {
        game.ckeckforSceneChange();
        game.clearEvents();
        while (manager.getContext().window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                game.manager.getContext().window.close();
            }
            game.setEvents(event);
        }
        sf::Time d = clock.restart();
        game.setDeltaTime(d.asSeconds());
        game.manager.getContext().window.clear();
        game.manager.initialize();
        game.manager.update();
        game.manager.handleInput();
        game.manager.render();
        game.manager.cleanup();
        game.manager.getContext().window.display();
    }
    return 0;
}
