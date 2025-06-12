// created by iagbuga
#ifndef NETWORK_H
#define NETWORK_H

#include <string>

class Network {
public:
    Network();
    std::string send(const std::string& data);
    std::string getP();

private:
    int sock;
};

#endif
