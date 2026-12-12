#include "GeneralInformationService_Academician.h"

#include <sstream>

GeneralInformationService_Academician::GeneralInformationService_Academician() {
    givenCourseCount = 0;
    adviseeCount = 0;
}

GeneralInformationService_Academician::~GeneralInformationService_Academician() {
}

void GeneralInformationService_Academician::parseAcademicianInfo(
    const std::vector<std::string>& lines) {
    fullName.clear();
    department.clear();

    for (const std::string& line : lines) {
        if (line.empty() || line[0] == '#')
            continue;

        std::stringstream stream(line);
        std::vector<std::string> fields;
        std::string field;
        while (std::getline(stream, field, '|'))
            fields.push_back(field);

        if (fields.size() >= 5 && fields[0] == "ACADEMICIAN" &&
            fields[1] == academicianId) {
            fullName = fields[3];
            department = fields[4];
            return;
        }
    }
}

void GeneralInformationService_Academician::countGivenCourses(
    const std::vector<std::string>& lines) {
    givenCourseCount = 0;

    for (const std::string& line : lines) {
        if (line.empty() || line[0] == '#')
            continue;

        std::stringstream stream(line);
        std::vector<std::string> fields;
        std::string field;
        while (std::getline(stream, field, '|'))
            fields.push_back(field);

        if (fields.size() >= 5 && fields[4] == academicianId)
            ++givenCourseCount;
    }
}

void GeneralInformationService_Academician::countAdvisees(
    const std::vector<std::string>& lines) {
    adviseeCount = 0;

    for (const std::string& line : lines) {
        if (line.empty() || line[0] == '#')
            continue;

        std::stringstream stream(line);
        std::vector<std::string> fields;
        std::string field;
        while (std::getline(stream, field, '|'))
            fields.push_back(field);

        if (fields.size() >= 6 && fields[0] == "STUDENT" &&
            fields[5] == academicianId)
            ++adviseeCount;
    }
}

void GeneralInformationService_Academician::loadGeneralInfo(
    std::string id, DataStorageManager& storage) {
    academicianId = id;
    usersList = storage.getUsersList();
    courseList = storage.getCourseList();

    parseAcademicianInfo(usersList);
    countGivenCourses(courseList);
    countAdvisees(usersList);
}

std::string GeneralInformationService_Academician::getFormattedInfo() const {
    if (fullName.empty())
        return "Akademisyen bilgisi bulunamadi.";

    return "Ad Soyad: " + fullName +
           "\nBolum: " + department +
           "\nVerdigi Ders Sayisi: " + std::to_string(givenCourseCount) +
           "\nDanisman Oldugu Ogrenci Sayisi: " + std::to_string(adviseeCount);
}
