#include "NetworkDevice.h"
#include <cstdlib>  
#include <ctime>    

NetworkDevice::NetworkDevice()
    : hostname("unknown"),
      ipAddress("0.0.0.0"),
      location("unknown"),
      vendor("unknown"),
      osVersion("unknown"),
      year(0),
      powerConsumption(0.0),
      isCritical(false)
{
}

NetworkDevice::NetworkDevice(const std::string& hostname,
                             const std::string& ipAddress,
                             const std::string& location,
                             const std::string& vendor,
                             const std::string& osVersion,
                             int year,
                             double powerConsumption,
                             bool isCritical)
    : hostname(hostname),
      ipAddress(ipAddress),
      location(location),
      vendor(vendor),
      osVersion(osVersion),
      year(year),
      powerConsumption(powerConsumption),
      isCritical(isCritical)
{
}

NetworkDevice::NetworkDevice(const NetworkDevice& other)
    : hostname(other.hostname),
      ipAddress(other.ipAddress),
      location(other.location),
      vendor(other.vendor),
      osVersion(other.osVersion),
      year(other.year),
      powerConsumption(other.powerConsumption),
      isCritical(other.isCritical)
{
}

NetworkDevice::~NetworkDevice() = default;

// Getters
std::string NetworkDevice::getHostname() const { return hostname; }
std::string NetworkDevice::getIpAddress() const { return ipAddress; }
std::string NetworkDevice::getLocation() const { return location; }
std::string NetworkDevice::getVendor() const { return vendor; }
std::string NetworkDevice::getOsVersion() const { return osVersion; }
int NetworkDevice::getYear() const { return year; }
double NetworkDevice::getPowerConsumption() const { return powerConsumption; }
bool NetworkDevice::getIsCritical() const { return isCritical; }

// Setters
void NetworkDevice::setHostname(const std::string& v) { hostname = v; }
void NetworkDevice::setIpAddress(const std::string& v) { ipAddress = v; }
void NetworkDevice::setLocation(const std::string& v) { location = v; }
void NetworkDevice::setVendor(const std::string& v) { vendor = v; }
void NetworkDevice::setOsVersion(const std::string& v) { osVersion = v; }
void NetworkDevice::setYear(int v) { year = v; }
void NetworkDevice::setPowerConsumption(double v) { powerConsumption = v; }
void NetworkDevice::setIsCritical(bool v) { isCritical = v; }

bool NetworkDevice::ping() const
{
    
    static bool seeded = false;
    if (!seeded) {
        std::srand((unsigned)std::time(nullptr));
        seeded = true;
    }
    return (std::rand() % 100) < 90; 
}
