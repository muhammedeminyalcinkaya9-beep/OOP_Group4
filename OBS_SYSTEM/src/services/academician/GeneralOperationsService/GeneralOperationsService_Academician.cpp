#include "GeneralOperationsService_Academician.h"

GeneralOperationsService_Academician::GeneralOperationsService_Academician() {
}

GeneralOperationsService_Academician::~GeneralOperationsService_Academician() {
}

std::string GeneralOperationsService_Academician::getGeneralInfo(
    std::string academicianId, DataStorageManager& storage) {
    generalInfoService.loadGeneralInfo(academicianId, storage);
    return generalInfoService.getFormattedInfo();
}
