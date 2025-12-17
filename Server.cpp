#include "Server.h"
#include <iostream>

Server::Server()
    : NetworkDevice(),
      role("unknown"),
      cpuCores(0),
      ramGB(0),
      storageGB(0)
{
}

Server::Server(const std::string& hostname,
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
               int storageGB)
    : NetworkDevice(hostname, ipAddress, location, vendor, osVersion,
                    year, powerConsumption, isCritical),
      role(role),
      cpuCores(cpuCores),
      ramGB(ramGB),
      storageGB(storageGB)
{
}

Server::Server(const Server& other)
    : NetworkDevice(other),
      role(other.role),
      cpuCores(other.cpuCores),
      ramGB(other.ramGB),
      storageGB(other.storageGB)
{
}

Server::~Server() = default;

void Server::printInfo() const
{
    std::cout << "=== Server Information ===" << std::endl;
    std::cout << "Hostname: " << hostname << std::endl;
    std::cout << "IP Address: " << ipAddress << std::endl;
    std::cout << "Location: " << location << std::endl;
    std::cout << "Vendor: " << vendor << std::endl;
    std::cout << "OS Version: " << osVersion << std::endl;
    std::cout << "Year: " << year << std::endl;
    std::cout << "Power Consumption: " << powerConsumption << " W" << std::endl;
    std::cout << "Critical: " << (isCritical ? "YES" : "NO") << std::endl;

    std::cout << "--- Server Specs ---" << std::endl;
    std::cout << "Role: " << role << std::endl;
    std::cout << "CPU Cores: " << cpuCores << std::endl;
    std::cout << "RAM: " << ramGB << " GB" << std::endl;
    std::cout << "Storage: " << storageGB << " GB" << std::endl;
}
