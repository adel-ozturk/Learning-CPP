#include <iostream>
#include <string>

struct DataPoint {
    double dValue;
    std::string sLabel;
    int iTimestamp;
};

void vProcessDataPoint(DataPoint& data) {
    data.dValue *= 1.1;
    data.iTimestamp += 1000;
    std::cout << "Processed (ref): " << data.sLabel << " = " << data.dValue << std::endl;
}

void vDisplayDataPoint(const DataPoint& data) {
    std::cout << "Data: " << data.sLabel << " | Value: " << data.dValue
              << " | Time: " << data.iTimestamp << std::endl;
}

void vSafeUpdateViaPointer(DataPoint* pData, double dNewValue) {
    if (pData == nullptr) {
        std::cout << "Warning: Null pointer passed to vSafeUpdateViaPointer." << std::endl;
        return;
    }
    pData->dValue = dNewValue;
    pData->iTimestamp += 500;
    std::cout << "Updated (ptr):   " << pData->sLabel << " = " << pData->dValue << std::endl;
}

int main() {
    DataPoint sensor1 = {25.5, "Temperature", 1000};
    DataPoint sensor2 = {100.0, "Temperature_Venus", 2000};

    std::cout << "=== Before Processing ===\n";
    vDisplayDataPoint(sensor1);
    vDisplayDataPoint(sensor2);

    // Reference stays bound to sensor2
    DataPoint& sensorRef = sensor2;
    std::cout << "\nReference value: " << sensorRef.dValue << std::endl;
    std::cout << "sensor2 and sensorRef share address: "
              << (&sensor2 == &sensorRef ? "true" : "false") << std::endl;

    vProcessDataPoint(sensorRef);

    // Pointer can be reassigned and checked for nullptr
    std::cout << "\n=== Pointer Flexibility & Null Safety ===\n";
    DataPoint* pActiveSensor = &sensor1;
    vSafeUpdateViaPointer(pActiveSensor, 27.8);

    pActiveSensor = nullptr;
    vSafeUpdateViaPointer(pActiveSensor, 99.9);

    // Dynamic allocation with safe cleanup
    std::cout << "\n=== Dynamic Sensor Allocation ===\n";
    DataPoint* pDynamicSensor = new DataPoint{1013.25, "Pressure", 3000};
    vDisplayDataPoint(*pDynamicSensor);
    vProcessDataPoint(*pDynamicSensor);
    delete pDynamicSensor;
    pDynamicSensor = nullptr;

    std::cout << "\n=== Final State ===\n";
    vDisplayDataPoint(sensor1);
    vDisplayDataPoint(sensor2);

    return 0;
}
