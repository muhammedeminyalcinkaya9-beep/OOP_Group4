#include "AdviseeAndClassListService_Academician.h"

#include <algorithm>
#include <sstream>

namespace {
std::vector<std::string> splitAdviseeFields(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, '|'))
        fields.push_back(field);
    return fields;
}
}

AdviseeAndClassListService_Academician::AdviseeAndClassListService_Academician() {
}

AdviseeAndClassListService_Academician::~AdviseeAndClassListService_Academician() {
}

void AdviseeAndClassListService_Academician::parseAdvisees(
    const std::vector<std::string>& lines) {
    adviseeIds.clear();
    adviseeNames.clear();

    for (const std::string& line : lines) {
        if (line.empty() || line[0] == '#')
            continue;

        const std::vector<std::string> fields = splitAdviseeFields(line);
        if (fields.size() >= 6 && fields[0] == "STUDENT" &&
            fields[5] == academicianId) {
            adviseeIds.push_back(fields[1]);
            adviseeNames.push_back(fields[3]);
        }
    }
}

void AdviseeAndClassListService_Academician::loadAdvisees(
    std::string id, DataStorageManager& storage) {
    academicianId = id;
    usersList = storage.getUsersList();
    enrollmentsList = storage.getEnrollmentsList();
    parseAdvisees(usersList);
}

std::string AdviseeAndClassListService_Academician::getFormattedAdvisees() const {
    if (adviseeIds.empty())
        return "Danisman ogrencisi bulunamadi.";

    std::string result;
    for (std::size_t i = 0; i < adviseeIds.size(); ++i) {
        if (i > 0)
            result += '\n';
        result += adviseeNames[i] + " (" + adviseeIds[i] + ")";
    }
    return result;
}

std::string AdviseeAndClassListService_Academician::getFormattedClassList(
    std::string courseCode, DataStorageManager& storage) const {
    bool courseExists = false;
    const std::vector<std::string> courses = storage.getCourseList();
    for (const std::string& line : courses) {
        if (line.empty() || line[0] == '#')
            continue;
        const std::vector<std::string> fields = splitAdviseeFields(line);
        if (!fields.empty() && fields[0] == courseCode) {
            courseExists = true;
            break;
        }
    }
    if (!courseExists)
        return "Ders bulunamadi.";

    std::vector<std::string> enrolledStudentIds;
    const std::vector<std::string> enrollments = storage.getEnrollmentsList();
    for (const std::string& line : enrollments) {
        const std::size_t firstArrow = line.find("->");
        if (firstArrow == std::string::npos)
            continue;

        const std::string studentId = line.substr(0, firstArrow);
        std::size_t itemStart = firstArrow + 2;
        while (itemStart < line.size()) {
            const std::size_t itemEnd = line.find("->", itemStart);
            const std::string item = line.substr(
                itemStart, itemEnd == std::string::npos ? std::string::npos : itemEnd - itemStart);
            const std::size_t colon = item.rfind(':');

            if (colon != std::string::npos && item.substr(0, colon) == courseCode &&
                item.substr(colon + 1) == "IP") {
                if (std::find(enrolledStudentIds.begin(), enrolledStudentIds.end(), studentId) ==
                    enrolledStudentIds.end())
                    enrolledStudentIds.push_back(studentId);
                break;
            }

            if (itemEnd == std::string::npos)
                break;
            itemStart = itemEnd + 2;
        }
    }

    if (enrolledStudentIds.empty())
        return "Bu derste aktif ogrenci bulunamadi.";

    const std::vector<std::string> users = storage.getUsersList();
    std::string result;
    for (const std::string& studentId : enrolledStudentIds) {
        for (const std::string& line : users) {
            if (line.empty() || line[0] == '#')
                continue;
            const std::vector<std::string> fields = splitAdviseeFields(line);
            if (fields.size() >= 4 && fields[0] == "STUDENT" && fields[1] == studentId) {
                if (!result.empty())
                    result += '\n';
                result += fields[3] + " (" + studentId + ")";
                break;
            }
        }
    }

    return result.empty() ? "Bu derste aktif ogrenci bulunamadi." : result;
}
