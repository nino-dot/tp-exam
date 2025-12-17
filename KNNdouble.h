#ifndef KNDOUBLE_H
#define KNDOUBLE_H

#include "TemplateKNN.h"
#include "NetworkDevice.h"

class KNNDouble : public KNN<NetworkDevice*> {
public:
    KNNDouble();
    KNNDouble(int k);

    
    double similarityMeasure(NetworkDevice*& a, NetworkDevice*& b) override;
};

#endif
