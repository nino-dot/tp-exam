#include "KNNDouble.h"
#include <cmath>

KNNDouble::KNNDouble() : KNN<NetworkDevice*>(1) {}

KNNDouble::KNNDouble(int k) : KNN<NetworkDevice*>(k) {}

double KNNDouble::similarityMeasure(NetworkDevice*& a, NetworkDevice*& b)
{
    
    double dp = a->getPowerConsumption() - b->getPowerConsumption();
    double dy = static_cast<double>(a->getYear() - b->getYear());

    return std::sqrt(dp * dp + dy * dy);
}
