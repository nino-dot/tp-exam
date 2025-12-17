#include <iostream>
#include <vector>

#include "NetworkInfrastructure.h"
#include "Server.h"
#include "Router.h"
#include "Switch.h"

int main()
{
    
    NetworkInfrastructure infra("ENSISA-Lab", "OPERATIONAL", 10);

    
    Server* s1 = new Server("srv-db-01", "10.0.0.10", "Mulhouse", "Dell", "Ubuntu 22.04",
                            2022, 250.0, true, "Database", 16, 64, 2000);

    Server* s2 = new Server("srv-web-01", "10.0.0.11", "Mulhouse", "HP", "Ubuntu 20.04",
                            2020, 180.0, false, "Web", 8, 32, 1000);

    Router* r1 = new Router("rtr-core-01", "10.0.0.1", "Mulhouse", "Cisco", "IOS-XE 17",
                            2021, 120.0, true, 8, "OSPF", 10000.0);

    Switch* sw1 = new Switch("sw-access-01", "10.0.0.2", "Mulhouse", "Cisco", "NX-OS 9",
                             2019, 80.0, false, 48);

    Switch* sw2 = new Switch("sw-access-02", "10.0.0.3", "Mulhouse", "HP", "ArubaOS 8",
                             2020, 75.0, false, 24);

   
    std::cout << "Add srv-db-01: " << (infra.addDevice(s1) ? "OK" : "FAIL") << std::endl;
    std::cout << "Add srv-web-01: " << (infra.addDevice(s2) ? "OK" : "FAIL") << std::endl;
    std::cout << "Add rtr-core-01: " << (infra.addDevice(r1) ? "OK" : "FAIL") << std::endl;
    std::cout << "Add sw-access-01: " << (infra.addDevice(sw1) ? "OK" : "FAIL") << std::endl;
    std::cout << "Add sw-access-02: " << (infra.addDevice(sw2) ? "OK" : "FAIL") << std::endl;

    Server* sDup = new Server("srv-db-01", "10.0.0.99", "Mulhouse", "Dell", "Ubuntu 22.04",
                              2023, 300.0, true, "Database", 32, 128, 4000);

    std::cout << "Add duplicate srv-db-01: " << (infra.addDevice(sDup) ? "OK" : "FAIL (expected)") << std::endl;

    
    std::cout << "\n--- LIST DEVICES (sorted by hostname) ---\n";
    infra.listDevices();

    
    std::cout << "\n--- SEARCH DEVICE ---\n";
    NetworkDevice* found = infra.searchDeviceByHostname("rtr-core-01");
    if (found) {
        std::cout << "Found rtr-core-01:\n";
        found->printInfo();
    } else {
        std::cout << "Not found\n";
    }

   
    std::cout << "\n--- AVERAGE POWER CONSUMPTION ---\n";
    std::cout << "Average power = " << infra.averagePowerConsumption() << " W" << std::endl;

   
    std::cout << "\n--- REMOVE DEVICE ---\n";
    std::cout << "Remove sw-access-01: " << (infra.removeDeviceByHostname("sw-access-01") ? "OK" : "FAIL") << std::endl;
    std::cout << "Remove unknown: " << (infra.removeDeviceByHostname("does-not-exist") ? "OK" : "FAIL (expected)") << std::endl;

    std::cout << "\n--- LIST DEVICES AFTER REMOVE ---\n";
    infra.listDevices();

    
    std::cout << "\n--- PREDICT DEVICE TYPE ---\n";

    NetworkDevice* target1 = new Server("mystery-01", "10.0.0.50", "Mulhouse", "Dell", "Ubuntu 22.04",
                                        2022, 240.0, true, "App", 8, 16, 500);

    std::string p1 = infra.predictDeviceType(target1, 3, "numerical");
    std::string p2 = infra.predictDeviceType(target1, 3, "categorical");

    std::cout << "Prediction for target1 (numerical): " << p1 << std::endl;
    std::cout << "Prediction for target1 (categorical): " << p2 << std::endl;

    delete s1;
    delete s2;
    delete r1;
    delete sw1;
    delete sw2;

    delete sDup;

    
    delete target1;

    return 0;
}
