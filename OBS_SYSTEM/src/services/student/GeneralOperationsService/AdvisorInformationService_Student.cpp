#include "AdvisorInformationService_Student.h"
#include <sstream>

AdvisorInformationService_Student::AdvisorInformationService_Student() {
}

AdvisorInformationService_Student::~AdvisorInformationService_Student() {
}


void AdvisorInformationService_Student::parseAdvisorInfo(std::vector<std::string> usersList) {

    advisorID = "";
    advisorName = "";
    advisorDepartment = "";

    // First find the student's advisor ID.
    for (const std::string& line : usersList) {
        std::stringstream ss(line);
        std::string field;
        std::vector<std::string> fields;

        while (std::getline(ss, field, '|')) {
            fields.push_back(field);
        }

        // Field 6 in the student record is the advisor ID.
        if (fields.size() >= 6 && fields[0] == "STUDENT" &&
            fields[1] == studentId) {
            advisorID = fields[5];
            break;
        }
    }

    if (advisorID.empty() || advisorID == "-")
        return;

    // Find the academician matching advisorID.
    for (const std::string& line : usersList) {
        std::stringstream ss(line);
        std::string field;
        std::vector<std::string> fields;

        while (std::getline(ss, field, '|')) {
            fields.push_back(field);
        }

        // Field 4 is full name and field 5 is department in the academician record.
        if (fields.size() >= 5 && fields[0] == "ACADEMICIAN" &&
            fields[1] == advisorID) {
            advisorName = fields[3];
            advisorDepartment = fields[4];
            break;
        }
    }
}


void AdvisorInformationService_Student::loadAdvisorInfo(
    std::string id, DataStorageManager& storage) {

    studentId = id;
    usersList = storage.getUsersList();

    parseAdvisorInfo(usersList);
}

std::string AdvisorInformationService_Student::getFormattedInfo() const {
    if (advisorID.empty() || advisorName.empty()) {
        return "Advisor information not found.";
    }

    return "Advisor: " + advisorName +
           "\nDepartment: " + advisorDepartment;
}
