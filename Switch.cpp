#include "Switch.h"
#include <iostream>

Switch::Switch()
    : NetworkDevice(),
      portCount(0)
{
}

Switch::Switch(const std::string& hostname,
               const std::string& ipAddress,
               const std::string& location,
               const std::string& vendor,
               const std::string& osVersion,
               int year,
               double powerConsumption,
               bool isCritical,
               int portCount)
    : NetworkDevice(hostname, ipAddress, location, vendor, osVersion,
                    year, powerConsumption, isCritical),
      portCount(portCount)
{
}

Switch::Switch(const Switch& other)
    : NetworkDevice(other),
      portCount(other.portCount)
{
}

Switch::~Switch() = default;

int Switch::getPortCount() const {
    return portCount;
}

void Switch::setPortCount(int portCount) {
    this->portCount = portCount;
}

void Switch::printInfo() const
{
    std::cout << "=== Switch Information ===" << std::endl;
    std::cout << "Hostname: " << hostname << std::endl;
    std::cout << "IP Address: " << ipAddress << std::endl;
    std::cout << "Location: " << location << std::endl;
    std::cout << "Vendor: " << vendor << std::endl;
    std::cout << "OS Version: " << osVersion << std::endl;
    std::cout << "Year: " << year << std::endl;
    std::cout << "Power Consumption: " << powerConsumption << " W" << std::endl;
    std::cout << "Critical: " << (isCritical ? "YES" : "NO") << std::endl;

    std::cout << "--- Switch Specs ---" << std::endl;
    std::cout << "Port Count: " << portCount << std::endl;
}
