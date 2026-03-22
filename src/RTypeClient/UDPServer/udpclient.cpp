#include "../include/UDPClient.hpp"

UDPClient::UDPClient() {
    this->isRunning = true;
    this->address = "127.0.0.1";
    this->port = 54000;
    this->socket.setBlocking(false);
}

UDPClient::UDPClient(unsigned short port, const std::string server_address) {
    this->isRunning = true;
    this->address = server_address;
    this->port = port;
    this->socket.setBlocking(false);
}

UDPClient::~UDPClient() { this->disconnectFromServer(); }

void UDPClient::startListening() {
    std::thread([this]() { this->listenForUpdates(); }).detach();
}

void UDPClient::run() {
    if (this->connectToServer()) {
        std::cout << "Connected to server." << std::endl;
        this->startListening();
    } else {
        std::cerr << "Failed to connect to server." << std::endl;
    }
}

void UDPClient::setNetworkListener(INetworkListener* listener) {
    this->listener = listener;
}

void UDPClient::becomeHost() {
    this->isHost = true;
    std::cout << "You are now the host." << std::endl;
}

bool UDPClient::getisHost() {
    return this->isHost;
}