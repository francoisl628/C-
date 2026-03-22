/*
** EPITECH PROJECT, 2024
** B-CPP-500-LIL-5-2-rtype-maxence.canler
** File description:
** Game
*/

#include "Game.hpp"

Game::Game(ECSManager &manager) : manager(manager) {}

float Game::getDeltaTime() { return deltaTime; }

void Game::setDeltaTime(float newDeltaTime) {
    deltaTime = newDeltaTime;
    for (const auto &entity : manager.entityComponents) {
        const auto &components = entity.second;
        DeltaTime *deltaTime = nullptr;

        for (auto &component : components) {
            if (auto deltaComp = dynamic_cast<DeltaTime *>(component))
                deltaTime = deltaComp;
        }
        if (deltaTime) {
            deltaTime->value = newDeltaTime;
        }
    }
}

void Game::clearEvents() { events.clear(); }

std::vector<sf::Event> Game::getEvents() { return events; }

void Game::setEvents(sf::Event &newEvents) {
    events.push_back(newEvents);
    for (const auto &entity : manager.entityComponents) {
        const auto &components = entity.second;
        InputControl *inputControl = nullptr;

        for (auto &component : components) {
            if (auto inputComp = dynamic_cast<InputControl *>(component))
                inputControl = inputComp;
        }
        if (inputControl) {
            inputControl->commands = events;
        }
    }
}

void Game::loadResources()
{
    manager.manageResources(
        {"./src/assets/parallax/Parallax1.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/parallax/Parallax2.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/parallax/Parallax3.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/player/player1.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/player/player2.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/player/player3.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/shoots/shoot1.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/shoots/shoot2.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/shoots/flash.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/enemy/enemy1.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/enemy/enemy2.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/enemy/enemy3.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/enemy/enemy4.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/enemy/enemy5.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/explosion/explosion.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/explosion/hit.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/asteroids/asteroid.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/asteroids/asteroid-small.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/buttons/0.png", ResourceType::Texture},
        ResourceAction::Load);
    manager.manageResources(
        {"./src/assets/fx/explosion.ogg", ResourceType::Sound},
        ResourceAction::Load);
    manager.manageResources({"./src/assets/fx/hit.ogg", ResourceType::Sound},
                            ResourceAction::Load);
    manager.manageResources({"./src/assets/fx/shot-1.ogg", ResourceType::Sound},
                            ResourceAction::Load);
    manager.manageResources({"./src/assets/fx/shot-2.ogg", ResourceType::Sound},
                            ResourceAction::Load);
    manager.manageResources({"./src/assets/fonts/pixel.ttf", ResourceType::Font},
                            ResourceAction::Load);

}

void Game::loadSceneMulti()
{
    manager.clearManager();
    auto dimension = manager.getContext().window.getSize();
    // Parallax 1
    manager.addParallax("./src/assets/parallax/Parallax1.png",
                        sf::Vector2f(0, 0), 5);
    manager.addParallax("./src/assets/parallax/Parallax2.png",
                        sf::Vector2f(0, 0), 4);
    manager.addParallax("./src/assets/parallax/Parallax3.png",
                        sf::Vector2f(0, 0), 3);
    manager.addParallax("./src/assets/parallax/Parallax1.png",
                        sf::Vector2f(dimension.x, 0), 2);
    manager.addParallax("./src/assets/parallax/Parallax2.png",
                        sf::Vector2f(dimension.x, 0), 1);
    manager.addParallax("./src/assets/parallax/Parallax3.png",
                        sf::Vector2f(dimension.x, 0), 0);

    // Player 1
    manager.addPlayer(sf::Vector2f(100, 100));

    // Ennemy Spwaner
    // if (manager.networkInterface->getisHost()) {
    //     Entity newEntity7 = manager.createEntity();
    //     manager.addComponent(newEntity7, new EnnemySpawn(
    //         1
    //     ));
    //     manager.addComponent(newEntity7, new DeltaTime(
    //         0
    //     ));
    //     Entity newEntity8 = manager.createEntity();
    //     manager.addComponent(newEntity8, new AsteroidSpawn(
    //         5
    //     ));
    //     manager.addComponent(newEntity8, new DeltaTime(
    //         0
    //     ));
    // }
    std::cout << "Scene Multi" << std::endl;
}

void Game::loadSceneSolo()
{
    manager.clearManager();
    auto dimension = manager.getContext().window.getSize();
    // Parallax 1
    manager.addParallax("./src/assets/parallax/Parallax1.png",
                        sf::Vector2f(0, 0), 5);
    manager.addParallax("./src/assets/parallax/Parallax2.png",
                        sf::Vector2f(0, 0), 4);
    manager.addParallax("./src/assets/parallax/Parallax3.png",
                        sf::Vector2f(0, 0), 3);
    manager.addParallax("./src/assets/parallax/Parallax1.png",
                        sf::Vector2f(dimension.x, 0), 2);
    manager.addParallax("./src/assets/parallax/Parallax2.png",
                        sf::Vector2f(dimension.x, 0), 1);
    manager.addParallax("./src/assets/parallax/Parallax3.png",
                        sf::Vector2f(dimension.x, 0), 0);

    // Player 1
    manager.addPlayer(sf::Vector2f(100, 100));

    // Player 2
    manager.addPlayer(sf::Vector2f(100, 300));

    // Ennemy Spwaner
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

}

void Game::loadSceneMenu()
{
    manager.clearManager();
    auto dimension = manager.getContext().window.getSize();
    auto dimensionImage = manager.getTexture("./src/assets/parallax/Parallax1.png").getSize();
    float scale = std::max(static_cast<float>(dimension.x) / dimensionImage.x,
                           static_cast<float>(dimension.y) / dimensionImage.y);
    Entity newEntity = manager.createEntity();
    manager.addComponent(newEntity, new Position(0, 0));
    manager.addComponent(newEntity, new Sprite(
        sf::Sprite(manager.getTexture("./src/assets/parallax/Parallax1.png")),
        sf::Vector2f(scale, scale),
        sf::IntRect(-1, -1, 1, 1)
    ));
    manager.addComponent(newEntity, new RenderOrder(
        0
    ));
    Entity newEntity1 = manager.createEntity();
    manager.addComponent(newEntity1, new Position(0, 0));
    manager.addComponent(newEntity1, new Sprite(
        sf::Sprite(manager.getTexture("./src/assets/parallax/Parallax2.png")),
        sf::Vector2f(scale, scale),
        sf::IntRect(-1, -1, 1, 1)
    ));
    manager.addComponent(newEntity1, new RenderOrder(
        1
    ));
    Entity newEntity2 = manager.createEntity();
    manager.addComponent(newEntity2, new Position(0, 0));
    manager.addComponent(newEntity2, new Sprite(
        sf::Sprite(manager.getTexture("./src/assets/parallax/Parallax3.png")),
        sf::Vector2f(scale, scale),
        sf::IntRect(-1, -1, 1, 1)
    ));
    manager.addComponent(newEntity2, new RenderOrder(
        2
    ));
    Entity newEntity3 = manager.createEntity();
    manager.addComponent(newEntity3, new Position(480, 30));
    manager.addComponent(newEntity3, new TextComponent(
        "R-Type",
        manager.getFont("./src/assets/fonts/pixel.ttf"),
        100,
        sf::Color::White
    ));
    Entity newEntity4 = manager.createEntity();
    manager.addComponent(newEntity4, new Position(dimension.x / 2 - (300 / 2), dimension.y / 2 - 100));
    manager.addComponent(newEntity4, new ButtonComponent(
        sf::Vector2f(300, 75),
        sf::Color::White,
        sf::Color::Red,
        "Solo",
        sf::Font(manager.getFont("./src/assets/fonts/pixel.ttf")),
        50,
        sf::Color::Black,
        ActionButton::SceneSolo
    ));
    manager.addComponent(newEntity4, new InputControl());
    Entity newEntity5 = manager.createEntity();
    manager.addComponent(newEntity5, new Position(dimension.x / 2 - (400 / 2), dimension.y / 2 + 20));
    manager.addComponent(newEntity5, new ButtonComponent(
        sf::Vector2f(400, 75),
        sf::Color::White,
        sf::Color::Red,
        "Multiplayer",
        sf::Font(manager.getFont("./src/assets/fonts/pixel.ttf")),
        50,
        sf::Color::Black,
        ActionButton::SceneMulti
    ));
    manager.addComponent(newEntity5, new InputControl());
}

void Game::ckeckforSceneChange()
{
    if (manager.sceneType == SceneType::Menu) {
        manager.entityComponents.clear();
        clearEvents();
        loadSceneMenu();
        manager.sceneType = SceneType::MenuLoaded;
    } else if (manager.sceneType == SceneType::Solo) {
        std::cout << "SceneType: " << static_cast<int>(manager.sceneType) << std::endl;
        manager.entityComponents.clear();
        clearEvents();
        loadSceneSolo();
        manager.sceneType = SceneType::SoloLoaded;
    } else if (manager.sceneType == SceneType::Multi) {
        manager.entityComponents.clear();
        clearEvents();
        loadSceneMulti();
        manager.sceneType = SceneType::MultiLoaded;
    }
}