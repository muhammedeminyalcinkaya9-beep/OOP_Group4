#ifndef GENERALOPERATIONSSERVICE_ACADEMICIAN_H
#define GENERALOPERATIONSSERVICE_ACADEMICIAN_H

#include <string>
#include "DataStorageManager.h"
#include "GeneralInformationService_Academician.h"

// Ana servis (Facade): akademisyenin genel bilgi alt servisini yonetir
class GeneralOperationsService_Academician {
private:
    GeneralInformationService_Academician generalInfoService;

public:
    GeneralOperationsService_Academician();
    ~GeneralOperationsService_Academician();

    std::string getGeneralInfo(std::string academicianId, DataStorageManager& storage);
};

#endif // GENERALOPERATIONSSERVICE_ACADEMICIAN_H
