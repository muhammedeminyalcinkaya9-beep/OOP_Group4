#include "GradeInformationService_Student.h"

#include <algorithm>
#include <sstream>

namespace {
std::vector<std::string> splitGradeFields(const std::string& line, char delimiter) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, delimiter))
        fields.push_back(field);
    return fields;
}
}

GradeInformationService_Student::GradeInformationService_Student() {
}

GradeInformationService_Student::~GradeInformationService_Student() {
}

void GradeInformationService_Student::parseCurrentCourses(
    const std::vector<std::string>& lines) {
    currentCourseCodes.clear();

    for (const std::string& line : lines) {
        const std::size_t arrow = line.find("->");
        if (arrow == std::string::npos || line.substr(0, arrow) != studentId)
            continue;

        std::size_t start = arrow + 2;
        while (start < line.size()) {
            const std::size_t end = line.find("->", start);
            const std::string item = line.substr(
                start, end == std::string::npos ? std::string::npos : end - start);
            const std::size_t colon = item.rfind(':');

            if (colon != std::string::npos && item.substr(colon + 1) == "IP") {
                const std::string code = item.substr(0, colon);
                if (std::find(currentCourseCodes.begin(), currentCourseCodes.end(), code) ==
                    currentCourseCodes.end())
                    currentCourseCodes.push_back(code);
            }

            if (end == std::string::npos)
                break;
            start = end + 2;
        }
    }
}

void GradeInformationService_Student::loadGrades(
    std::string id, DataStorageManager& storage) {
    studentId = id;
    gradesList = storage.getGradesList();
    enrollmentsList = storage.getEnrollmentsList();
    parseCurrentCourses(enrollmentsList);
}

std::string GradeInformationService_Student::getFormattedGrades() const {
    std::string result;
    std::string currentSection;

    for (const std::string& line : gradesList) {
        if (line.empty() || line[0] == '#')
            continue;

        if (line.front() == '[' && line.back() == ']') {
            currentSection = line.substr(1, line.size() - 2);
            const std::size_t colon = currentSection.find(':');
            if (colon == std::string::npos ||
                std::find(currentCourseCodes.begin(), currentCourseCodes.end(),
                          currentSection.substr(0, colon)) == currentCourseCodes.end())
                currentSection.clear();
            continue;
        }

        if (currentSection.empty())
            continue;

        const std::vector<std::string> fields = splitGradeFields(line, '|');
        if (fields.size() < 2 || fields[0] != studentId)
            continue;

        if (!result.empty())
            result += '\n';
        result += currentSection + " - " + fields[1];
    }

    if (result.empty())
        return "No grades found for active courses.";
    return result;
}

std::string GradeInformationService_Student::getFormattedGradesByCourse(
    std::string courseCode) const {
    if (std::find(currentCourseCodes.begin(), currentCourseCodes.end(), courseCode) ==
        currentCourseCodes.end())
        return "This course is not active this semester.";

    std::string result;
    std::string currentSection;
    for (const std::string& line : gradesList) {
        if (line.empty() || line[0] == '#')
            continue;

        if (line.front() == '[' && line.back() == ']') {
            currentSection = line.substr(1, line.size() - 2);
            if (currentSection.rfind(courseCode + ":", 0) != 0)
                currentSection.clear();
            continue;
        }

        if (currentSection.empty())
            continue;
        const std::vector<std::string> fields = splitGradeFields(line, '|');
        if (fields.size() >= 2 && fields[0] == studentId) {
            if (!result.empty())
                result += '\n';
            result += currentSection.substr(courseCode.size() + 1) + " - " + fields[1];
        }
    }

    if (result.empty())
        return "No grades found for this course.";
    return result;
}

const std::vector<std::string>& GradeInformationService_Student::getCurrentCourseCodes() const {
    return currentCourseCodes;
}
