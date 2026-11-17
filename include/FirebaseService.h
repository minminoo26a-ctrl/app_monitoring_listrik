#ifndef FIREBASE_SERVICE_H
#define FIREBASE_SERVICE_H

#include "ElectricityData.h"

void initFirebase();

bool sendToFirebase(const ElectricityData& data);

bool isFirebaseReady();

#endif