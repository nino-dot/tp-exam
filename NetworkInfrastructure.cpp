#include "NetworkInfrastructure.h"

#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <vector>

#include "Server.h"
#include "Router.h"
#include "Switch.h"
#include "KNNdouble.h"
#include "KNNString.h"



NetworkInfrastructure::NetworkInfrastructure()
    : name("unknown"), status("unknown"), maxDevices(0)
{
}

NetworkInfrastructure::NetworkInfrastructure(const std::string& name,
                                             const std::string& status,
                                             int maxDevices)
    : name(name), status(status), maxDevices(maxDevices)
{
}



std::string NetworkInfrastructure::getName() const { return name; }
std::string NetworkInfrastructure::getStatus() const { return status; }
int NetworkInfrastructure::getMaxDevices() const { return maxDevices; }
int NetworkInfrastructure::getDeviceCount() const { return (int)devices.size(); }

void NetworkInfrastructure::setName(const std::string& v) { name = v; }
void NetworkInfrastructure::setStatus(const std::string& v) { status = v; }
void NetworkInfrastructure::setMaxDevices(int v) { maxDevices = v; }



std::size_t NetworkInfrastructure::findIndexByHostname(const std::string& h, bool& found) const
{
    auto it = std::lower_bound(
        devices.begin(), devices.end(), h,
        [](const NetworkDevice* dev, const std::string& hostname) {
            return dev->getHostname() < hostname;
        }
    );

    if (it != devices.end() && (*it)->getHostname() == h) {
        found = true;
        return (std::size_t)std::distance(devices.begin(), it);
    }

    found = false;
    return (std::size_t)std::distance(devices.begin(), it);
}



bool NetworkInfrastructure::addDevice(NetworkDevice* device)
{
    if (device == nullptr) return false;

    if (maxDevices > 0 && (int)devices.size() >= maxDevices)
        return false;

    bool found = false;
    std::size_t idx = findIndexByHostname(device->getHostname(), found);

    if (found) return false; // hostname déjà existant

    devices.insert(devices.begin() + (long)idx, device);
    return true;
}

NetworkDevice* NetworkInfrastructure::searchDeviceByHostname(const std::string& hostname) const
{
    bool found = false;
    std::size_t idx = findIndexByHostname(hostname, found);
    if (!found) return nullptr;
    return devices[idx];
}

bool NetworkInfrastructure::removeDeviceByHostname(const std::string& hostname)
{
    bool found = false;
    std::size_t idx = findIndexByHostname(hostname, found);
    if (!found) return false;

    devices.erase(devices.begin() + (long)idx);
    return true;
}



double NetworkInfrastructure::averagePowerConsumption() const
{
    if (devices.empty()) return 0.0;

    double sum = 0.0;
    for (NetworkDevice* d : devices)
        sum += d->getPowerConsumption();

    return sum / (double)devices.size();
}



void NetworkInfrastructure::listDevices() const
{
    std::cout << "=== Network Infrastructure: " << name << " ===\n";
    std::cout << "Status: " << status << "\n";
    std::cout << "Devices (" << devices.size() << "/" << maxDevices << ")\n";

    for (NetworkDevice* d : devices) {
        if (d) {
            std::cout << "--------------------------\n";
            d->printInfo();
        }
    }
    std::cout << "--------------------------\n";
}

std::string NetworkInfrastructure::predictDeviceType(NetworkDevice* target,
                                                     int k,
                                                     const std::string& mode)
{
    if (target == nullptr)
        throw std::runtime_error("predictDeviceType: target is null");

    if (devices.empty())
        throw std::runtime_error("predictDeviceType: no devices in infrastructure");

    if (k <= 0)
        throw std::runtime_error("predictDeviceType: k must be >= 1");

    std::vector<int> neighbours;

    if (mode == "numerical") {
        KNNDouble knn(k);
        neighbours = knn.findNearestNeighbours(devices, target);
    }
    else if (mode == "categorical") {
        KNNString knn(k);
        neighbours = knn.findNearestNeighbours(devices, target);
    }
    else {
        throw std::runtime_error(
            "predictDeviceType: mode must be 'numerical' or 'categorical'");
    }

    int serverVotes = 0;
    int routerVotes = 0;
    int switchVotes = 0;

    for (int idx : neighbours) {
        NetworkDevice* d = devices[idx];

        if (dynamic_cast<Server*>(d)) serverVotes++;
        else if (dynamic_cast<Router*>(d)) routerVotes++;
        else if (dynamic_cast<Switch*>(d)) switchVotes++;
    }

    if (serverVotes >= routerVotes && serverVotes >= switchVotes)
        return "Server";
    if (routerVotes >= serverVotes && routerVotes >= switchVotes)
        return "Router";
    if (switchVotes >= serverVotes && switchVotes >= routerVotes)
        return "Switch";

    return "Unknown";
}
