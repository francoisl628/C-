#ifndef SERVER_HPP
#define SERVER_HPP

#include "../Data/CommunicationData.hpp"
#include "InterfaceServer.hpp"

#define DEFAULT_SERVER_PORT 9000

// server class implementing the IServer interface
// for the override function doc; check InterfaceServer.hpp
class Server : public IServer {
  public:
    /**
     * @brief Init server with UDP socket listening on the default port
     * DEFAULT_SERVER_PORT
     */
    Server();

    /**
     * @brief Init server with UDP socket listening on the specified port
     * @param port Port to be used by the server (must be a non-negative
     * integer)
     */
    Server(unsigned short port);
    ~Server();

    void start() override;
    void stop() override;
    void send(const std::string &message,
              const asio::ip::udp::endpoint &destination) override;
    void setPacketHandler(std::function<void(const std::string &,
                                             const asio::ip::udp::endpoint &)>
                              handler) override;

    /**
     * @brief Transform the given CommunicationData into formatted data able to
     * be send and receive by the client
     * @param data The CommunicationData object that needs to be transformed
     */
    std::string serializeData(const CommunicationData &data);

    /**
     * @brief Transform a data object receive from client into a
     * CommunicationData object
     * @param data The data object to be transformed
     */
    CommunicationData deserializeData(const std::string &data);

  private:
    /**
     * @brief Prepare the server to receive packets in an asynchrone way
     */
    void startReceive();

    /**
     * @brief This function is designed to be used as a callback for packet
     * reception and should be associated with the server's packet handler
     * @param error Info on the error (if there is one)
     * @param bytes_transferred The size of bytes received
     */
    void handleReceive(const asio::error_code &error,
                       std::size_t bytes_transferred);

    /**
     * @brief Automatically called by Asio after a message send
     * @param message The message sent
     * @param error Provides information about any errors that occurred during
     * sending
     * @param bytes_transferred Number of bytes send in the message
     */
    void handleSend(std::shared_ptr<std::string> message,
                    const asio::error_code &error,
                    std::size_t bytes_transferred);

    // Input Output context for the asynchrone operations, facilitates
    // asynchronous network operations
    asio::io_context io_context_;
    // UDP socket used for network communication
    asio::ip::udp::socket socket_;
    // Stores information about the remote endpoint for incoming network
    // connections
    asio::ip::udp::endpoint remote_endpoint_;
    // Buffer used to store incoming data from the network
    std::array<char, 1024> recv_buffer_;
    // Threads used for handling asynchronous operations and packet processing
    std::vector<std::thread> threads_;
    // Function to handle incoming packets, set by setPacketHandler()
    std::function<void(const std::string &, const asio::ip::udp::endpoint &)>
        packet_handler_;
};

#endif // !SERVER_HPP