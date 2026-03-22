#include <asio.hpp>

#ifndef I_SERVER_HPP
#define I_SERVER_HPP

#include <functional>
#include <iostream>
#include <vector>

// Interface containing the required function to implement in the server
class IServer {
  public:
    virtual ~IServer() {}

    /**
     * @brief Start the server with the initialisation of the required
     * ressources, and the listening for connections
     */
    virtual void start() = 0;

    /**
     * @brief Stop the server, destroy all the ressources used by the server and
     * stop the threads
     */
    virtual void stop() = 0;

    /**
     * @brief Send a message to a specific client using UDP
     * @param message The message to be send, must be in binary format
     * @param destination The client who will receive the specified message
     */
    virtual void send(const std::string &message,
                      const asio::ip::udp::endpoint &destination) = 0;

    /**
     * @brief Set a callback function for each packet receive, this way the
     * server can handle correctly the data
     * @param handler The function to be call
     */
    virtual void
    setPacketHandler(std::function<void(const std::string &,
                                        const asio::ip::udp::endpoint &)>
                         handler) = 0;
};

#endif // !I_SERVER_HPP