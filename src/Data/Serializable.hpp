#ifndef SERIALIZABLE_HPP
#define SERIALIZABLE_HPP

#include <SFML/Network.hpp>

// simple IComponent class example
// class IComponent {
//     public:
//         int value;

//         IComponent() {
//             this->value = 0;
//         }

//         IComponent(int value) {
//             this->value = value;
//         }
// };

// basic serializable class
// class Serializable {
//     private:
//         /**
//          * @brief Take a given component to use for serialization
//         */
//         Serializable(IComponent component) {
//             this->component = component;
//         }

//         /**
//          * @brief Take a given sf::Packet to use for deserialization
//         */
//         Serializable(sf::Packet packet) {
//             this->packet = packet;
//         }

//         /**
//          * @brief Given the component it extract its data and turn it into
//          binary with sf::Packet
//          * @return binary sf::Packet
//         */
//         sf::Packet serialize() {
//             sf::Packet packet;
//             packet << component.value;
//             return packet;
//         }

//         /**
//          * @brief Given the sf::Packet it extract its data and turn it into
//          an IComponent class
//          * @return IComponent class
//         */
//         IComponent deserialize() {
//             int value;
//             this->packet >> value;
//             return IComponent(value);
//         }

//     public:
//         IComponent component;
//         sf::Packet packet;
// };

#endif // !SERIALIZABLE_HPP