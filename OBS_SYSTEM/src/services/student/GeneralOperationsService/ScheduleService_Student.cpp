#include "ScheduleService_Student.h"

#include <algorithm>
#include <sstream>

namespace {
std::vector<std::string> splitScheduleFields(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, '|'))
        fields.push_back(field);
    return fields;
}
}

ScheduleService_Student::ScheduleService_Student() {
}

ScheduleService_Student::~ScheduleService_Student() {
}

void ScheduleService_Student::parseActiveCourses(
    const std::vector<std::string>& enrollments) {
    activeCourseCodes.clear();

    for (const std::string& line : enrollments) {
        const std::size_t firstArrow = line.find("->");
        if (firstArrow == std::string::npos ||
            line.substr(0, firstArrow) != studentId)
            continue;

        std::size_t itemStart = firstArrow + 2;
        while (itemStart < line.size()) {
            const std::size_t itemEnd = line.find("->", itemStart);
            const std::string item = line.substr(
                itemStart, itemEnd == std::string::npos ? std::string::npos : itemEnd - itemStart);
            const std::size_t colon = item.rfind(':');

            if (colon != std::string::npos && item.substr(colon + 1) == "IP") {
                const std::string code = item.substr(0, colon);
                if (std::find(activeCourseCodes.begin(), activeCourseCodes.end(), code) ==
                    activeCourseCodes.end())
                    activeCourseCodes.push_back(code);
            }

            if (itemEnd == std::string::npos)
                break;
            itemStart = itemEnd + 2;
        }
    }
}

void ScheduleService_Student::loadSchedule(std::string id, DataStorageManager& storage) {
    studentId = id;
    enrollmentsList = storage.getEnrollmentsList();
    scheduleList = storage.getScheduleList();
    parseActiveCourses(enrollmentsList);
}

std::string ScheduleService_Student::getFormattedSchedule() const {
    std::string result;

    for (const std::string& line : scheduleList) {
        if (line.empty() || line[0] == '#')
            continue;

        const std::vector<std::string> fields = splitScheduleFields(line);
        if (fields.size() < 4 ||
            std::find(activeCourseCodes.begin(), activeCourseCodes.end(), fields[0]) ==
                activeCourseCodes.end())
            continue;

        if (!result.empty())
            result += "\n";
        result += fields[0] + " | " + fields[1] + " | " + fields[2] + " | " + fields[3];
    }

    if (result.empty())
        return "Aktif dersler icin haftalik program bulunamadi.";
    return result;
}
