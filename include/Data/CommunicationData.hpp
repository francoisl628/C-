#ifndef COMMUNICATION_DATA_HPP
#define COMMUNICATION_DATA_HPP

#include <iostream>

// Container for the transmitting datas, each data sent from/to the server must
// be formatted using the class functions
class CommunicationData {
  public:
    /**
     * @brief Transform the given data into binary format
     */
    static std::string serialize();

    /**
     * @brief Transform the binary given data into object
     */
    static void deserialize();
};

#endif // !COMMUNICATION_DATA_HPP