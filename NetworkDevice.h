#ifndef NETWORKDEVICE_H
#define NETWORKDEVICE_H

#include <string>

class NetworkDevice {
protected:
    std::string hostname;
    std::string ipAddress;
    std::string location;
    std::string vendor;
    std::string osVersion;
    int year;
    double powerConsumption; 
    bool isCritical;

public:
    
    NetworkDevice();                                   
    NetworkDevice(const std::string& hostname,
                  const std::string& ipAddress,
                  const std::string& location,
                  const std::string& vendor,
                  const std::string& osVersion,
                  int year,
                  double powerConsumption,
                  bool isCritical);                    
    NetworkDevice(const NetworkDevice& other);         

    
    virtual ~NetworkDevice();

    // Getters
    std::string getHostname() const;
    std::string getIpAddress() const;
    std::string getLocation() const;
    std::string getVendor() const;
    std::string getOsVersion() const;
    int getYear() const;
    double getPowerConsumption() const;
    bool getIsCritical() const;

    
    void setHostname(const std::string& hostname);
    void setIpAddress(const std::string& ipAddress);
    void setLocation(const std::string& location);
    void setVendor(const std::string& vendor);
    void setOsVersion(const std::string& osVersion);
    void setYear(int year);
    void setPowerConsumption(double powerConsumption);
    void setIsCritical(bool isCritical);

    
    bool ping() const;

    
    virtual void printInfo() const = 0;
};

#endif
