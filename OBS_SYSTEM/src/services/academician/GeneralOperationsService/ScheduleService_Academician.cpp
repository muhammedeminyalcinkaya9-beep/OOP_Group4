#include "ScheduleService_Academician.h"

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

ScheduleService_Academician::ScheduleService_Academician() {
}

ScheduleService_Academician::~ScheduleService_Academician() {
}

void ScheduleService_Academician::parseGivenCourses(
    const std::vector<std::string>& lines) {
    givenCourseCodes.clear();

    for (const std::string& line : lines) {
        if (line.empty() || line[0] == '#')
            continue;

        const std::vector<std::string> fields = splitScheduleFields(line);
        if (fields.size() >= 5 && fields[4] == academicianId &&
            std::find(givenCourseCodes.begin(), givenCourseCodes.end(), fields[0]) ==
                givenCourseCodes.end())
            givenCourseCodes.push_back(fields[0]);
    }
}

void ScheduleService_Academician::loadSchedule(
    std::string id, DataStorageManager& storage) {
    academicianId = id;
    courseList = storage.getCourseList();
    scheduleList = storage.getScheduleList();
    parseGivenCourses(courseList);
}

std::string ScheduleService_Academician::getFormattedSchedule() const {
    std::string result;

    for (const std::string& line : scheduleList) {
        if (line.empty() || line[0] == '#')
            continue;

        const std::vector<std::string> fields = splitScheduleFields(line);
        if (fields.size() < 4 ||
            std::find(givenCourseCodes.begin(), givenCourseCodes.end(), fields[0]) ==
                givenCourseCodes.end())
            continue;

        if (!result.empty())
            result += '\n';
        result += fields[0] + " | " + fields[1] + " | " + fields[2] + " | " + fields[3];
    }

    if (result.empty())
        return "Verdiginiz dersler icin haftalik program bulunamadi.";
    return result;
}
