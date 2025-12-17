#ifndef SERVER_H
#define SERVER_H

#include "NetworkDevice.h"
#include <string>

class Server : public NetworkDevice {
private:
    std::string role;      
    int cpuCores;
    int ramGB;
    int storageGB;

public:
    
    Server();  

    Server(const std::string& hostname,
           const std::string& ipAddress,
           const std::string& location,
           const std::string& vendor,
           const std::string& osVersion,
           int year,
           double powerConsumption,
           bool isCritical,
           const std::string& role,
           int cpuCores,
           int ramGB,
           int storageGB);

    Server(const Server& other);

    
    ~Server() override;

    
    void printInfo() const override;
    
};

#endif
