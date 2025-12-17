#ifndef ROUTER_H
#define ROUTER_H

#include "NetworkDevice.h"
#include <string>

class Router : public NetworkDevice {
private:
    int numPorts;                 
    std::string routingProtocol;  
    double throughputMbps;        

public:
    
    Router();

    Router(const std::string& hostname,
           const std::string& ipAddress,
           const std::string& location,
           const std::string& vendor,
           const std::string& osVersion,
           int year,
           double powerConsumption,
           bool isCritical,
           int numPorts,
           const std::string& routingProtocol,
           double throughputMbps);

    Router(const Router& other);

    ~Router() override;

    
    void printInfo() const override;

    
    int getNumPorts() const;
    std::string getRoutingProtocol() const;
    double getThroughputMbps() const;

    void setNumPorts(int n);
    void setRoutingProtocol(const std::string& p);
    void setThroughputMbps(double t);
};

#endif
