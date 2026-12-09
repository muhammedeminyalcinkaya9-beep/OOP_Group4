#include "GeneralInformationService_Student.h"

GeneralInformationService_Student::GeneralInformationService_Student()
    : activeCourseCount(0) {
}

GeneralInformationService_Student::~GeneralInformationService_Student() {
}

std::string GeneralInformationService_Student::calculateClassLevel(std::string regYear, std::string prep) {
    return "";
}

void GeneralInformationService_Student::parseUserInfo(std::vector<std::string> usersList) {
}

void GeneralInformationService_Student::parseActiveCourseCount(std::vector<std::string> enrollmentsList) {
}

void GeneralInformationService_Student::loadGeneralInfo(std::string id, DataStorageManager& storage) {
}

std::string GeneralInformationService_Student::getFormattedInfo() const {
    return "";
}
