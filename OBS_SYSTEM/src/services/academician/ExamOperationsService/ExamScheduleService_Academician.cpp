#include "ExamScheduleService_Academician.h"

#include <algorithm>
#include <sstream>

namespace {
std::vector<std::string> splitExamFields(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, '|'))
        fields.push_back(field);
    return fields;
}
}

ExamScheduleService_Academician::ExamScheduleService_Academician() {
}

ExamScheduleService_Academician::~ExamScheduleService_Academician() {
}

void ExamScheduleService_Academician::parseGivenCourses(
    const std::vector<std::string>& lines) {
    givenCourseCodes.clear();

    for (const std::string& line : lines) {
        if (line.empty() || line[0] == '#')
            continue;

        const std::vector<std::string> fields = splitExamFields(line);
        if (fields.size() >= 5 && fields[4] == academicianId &&
            std::find(givenCourseCodes.begin(), givenCourseCodes.end(), fields[0]) ==
                givenCourseCodes.end())
            givenCourseCodes.push_back(fields[0]);
    }
}

void ExamScheduleService_Academician::loadExamSchedule(
    std::string id, DataStorageManager& storage) {
    academicianId = id;
    courseList = storage.getCourseList();
    examScheduleList = storage.getExamScheduleList();
    parseGivenCourses(courseList);
}

std::string ExamScheduleService_Academician::getFormattedExamSchedule() const {
    std::string result;

    for (const std::string& line : examScheduleList) {
        if (line.empty() || line[0] == '#')
            continue;

        const std::vector<std::string> fields = splitExamFields(line);
        if (fields.size() < 5 ||
            std::find(givenCourseCodes.begin(), givenCourseCodes.end(), fields[0]) ==
                givenCourseCodes.end())
            continue;

        if (!result.empty())
            result += '\n';
        result += fields[0] + " - " + fields[1] + " | " + fields[2] + " " +
                  fields[3] + " | " + fields[4];
    }

    if (result.empty())
        return "Verdiginiz dersler icin sinav takvimi bulunamadi.";
    return result;
}
