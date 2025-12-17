#include "Router.h"
#include <iostream>

Router::Router()
    : NetworkDevice(),
      numPorts(0),
      routingProtocol("unknown"),
      throughputMbps(0.0)
{
}

Router::Router(const std::string& hostname,
               const std::string& ipAddress,
               const std::string& location,
               const std::string& vendor,
               const std::string& osVersion,
               int year,
               double powerConsumption,
               bool isCritical,
               int numPorts,
               const std::string& routingProtocol,
               double throughputMbps)
    : NetworkDevice(hostname, ipAddress, location, vendor, osVersion,
                    year, powerConsumption, isCritical),
      numPorts(numPorts),
      routingProtocol(routingProtocol),
      throughputMbps(throughputMbps)
{
}

Router::Router(const Router& other)
    : NetworkDevice(other),
      numPorts(other.numPorts),
      routingProtocol(other.routingProtocol),
      throughputMbps(other.throughputMbps)
{
}

Router::~Router() = default;

void Router::printInfo() const
{
    std::cout << "=== Router Information ===" << std::endl;
    std::cout << "Hostname: " << hostname << std::endl;
    std::cout << "IP Address: " << ipAddress << std::endl;
    std::cout << "Location: " << location << std::endl;
    std::cout << "Vendor: " << vendor << std::endl;
    std::cout << "OS Version: " << osVersion << std::endl;
    std::cout << "Year: " << year << std::endl;
    std::cout << "Power Consumption: " << powerConsumption << " W" << std::endl;
    std::cout << "Critical: " << (isCritical ? "YES" : "NO") << std::endl;

    std::cout << "--- Router Specs ---" << std::endl;
    std::cout << "Ports: " << numPorts << std::endl;
    std::cout << "Routing Protocol: " << routingProtocol << std::endl;
    std::cout << "Throughput: " << throughputMbps << " Mbps" << std::endl;
}

// Getters / Setters optionnels
int Router::getNumPorts() const { return numPorts; }
std::string Router::getRoutingProtocol() const { return routingProtocol; }
double Router::getThroughputMbps() const { return throughputMbps; }

void Router::setNumPorts(int n) { numPorts = n; }
void Router::setRoutingProtocol(const std::string& p) { routingProtocol = p; }
void Router::setThroughputMbps(double t) { throughputMbps = t; }
