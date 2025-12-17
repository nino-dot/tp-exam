#ifndef NETWORKINFRASTRUCTURE_H
#define NETWORKINFRASTRUCTURE_H

#include <string>
#include <vector>
#include "NetworkDevice.h"

class NetworkInfrastructure {
private:
    std::string name;
    std::string status;
    int maxDevices;

    std::vector<NetworkDevice*> devices; 

    
    std::size_t findIndexByHostname(const std::string& hostname, bool& found) const;

public:
    
    NetworkInfrastructure();
    NetworkInfrastructure(const std::string& name,
                          const std::string& status,
                          int maxDevices);

    
    std::string getName() const;
    std::string getStatus() const;
    int getMaxDevices() const;
    int getDeviceCount() const;

    void setName(const std::string& name);
    void setStatus(const std::string& status);
    void setMaxDevices(int maxDevices);

    
    void listDevices() const;

    
    bool addDevice(NetworkDevice* device);

    
    NetworkDevice* searchDeviceByHostname(const std::string& hostname) const;

    
    bool removeDeviceByHostname(const std::string& hostname);

    
    double averagePowerConsumption() const;
};

#endif
