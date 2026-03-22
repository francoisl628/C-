#include "include/Server.hpp"

#include <iostream>

void help() {
    std::cout << "RType Server Help" << std::endl;
    std::cout << "You can precise the port to use :" << std::endl;
    std::cout << "\t./bin/rtype_server 9999" << std::endl;
    std::cout << "By default it use the port 54000" << std::endl;
}

int main(int argc, char *argv[]) {
    if (argc == 2) {
        unsigned short port = std::stoi(argv[1]);
        Server server(port);
    } else if (argc == 1) {
        Server server(54000);
    } else {
        help();
    }

    return 0;
}
