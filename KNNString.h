#ifndef KNNSTRING_H
#define KNNSTRING_H

#include "templateKNN.h"
#include "NetworkDevice.h"
#include <string>

class KNNString : public KNN<NetworkDevice*> {
public:
    KNNString();
    KNNString(int k);

    double similarityMeasure(NetworkDevice*& a, NetworkDevice*& b) override;

private:
    static int levenshteinDistance(const std::string& s1, const std::string& s2);
};

#endif
