#include "GeneralInformationService_Student.h"

#include <sstream>
#include <vector>

GeneralInformationService_Student::GeneralInformationService_Student()
    : activeCourseCount(0),
      currentYear(2026) {
}

GeneralInformationService_Student::~GeneralInformationService_Student() {
}

std::string GeneralInformationService_Student::calculateClassLevel(std::string regYear, std::string prep) {
    if (prep == "NO")
        return "Preparatory";

    if (studentId.size() < 4 || regYear.size() < 2)
        return "Not Specified";

    try {
        int admissionYear = 2000 + std::stoi(regYear);
        int classNumber = currentYear - admissionYear;
        if (classNumber < 1)
            classNumber = 1;

        if (classNumber == 1)
            return "1st Year";
        if (classNumber == 2)
            return "2nd Year";
        if (classNumber == 3)
            return "3rd Year";
        return std::to_string(classNumber) + "th Year";
    }
    catch (...) {
        return "Could not calculate class level";
    }
}

void GeneralInformationService_Student::parseUserInfo(std::vector<std::string> usersList) {
    fullName.clear();
    department.clear();
    registrationYear.clear();
    prepStatus.clear();
    classOfStudent.clear();

    for (const std::string& line : usersList) {
        if (line.empty() || line[0] == '#')
            continue;

        std::stringstream stream(line);
        std::vector<std::string> fields;
        std::string field;

        while (std::getline(stream, field, '|'))
            fields.push_back(field);

        if (fields.size() >= 6 && fields[0] == "STUDENT" &&
            fields[1] == studentId) {
            fullName = fields[3];
            department = fields[4];
            prepStatus = fields.size() >= 7 ? fields[6] : "";

            if (studentId.size() >= 2)
                registrationYear = studentId.substr(0, 2);

            classOfStudent = calculateClassLevel(registrationYear, prepStatus);
            return;
        }
    }
}

void GeneralInformationService_Student::parseActiveCourseCount(std::vector<std::string> enrollmentsList) {
    activeCourseCount = 0;

    for (const std::string& line : enrollmentsList) {
        if (line.empty() || line[0] == '#')
            continue;

        const std::string delimiter = "->";
        std::size_t firstDelimiter = line.find(delimiter);
        if (firstDelimiter == std::string::npos ||
            line.substr(0, firstDelimiter) != studentId)
            continue;

        std::size_t itemStart = firstDelimiter + delimiter.length();
        while (itemStart < line.length()) {
            std::size_t itemEnd = line.find(delimiter, itemStart);
            std::string courseEntry = line.substr(
                itemStart,
                itemEnd == std::string::npos ? std::string::npos : itemEnd - itemStart);

            std::size_t gradeSeparator = courseEntry.rfind(':');
            if (gradeSeparator != std::string::npos &&
                courseEntry.substr(gradeSeparator + 1) == "IP")
                ++activeCourseCount;

            if (itemEnd == std::string::npos)
                break;
            itemStart = itemEnd + delimiter.length();
        }
    }
}

void GeneralInformationService_Student::loadGeneralInfo(std::string id, DataStorageManager& storage, int simYear) {
    studentId = id;
    activeCourseCount = 0;
    currentYear = simYear;

    usersList = storage.getUsersList();
    enrollmentsList = storage.getEnrollmentsList();

    parseUserInfo(usersList);
    parseActiveCourseCount(enrollmentsList);
}

std::string GeneralInformationService_Student::getFormattedInfo() const {
    if (fullName.empty())
        return "Student information not found.";

    return "Full Name: " + fullName +
           "\nDepartment: " + department +
           "\nClass Level: " + classOfStudent +
           "\nActive Courses: " + std::to_string(activeCourseCount);
}
