#include "CourseScheduleService_Academician.h"

#include <algorithm>
#include <sstream>

namespace {
std::vector<std::string> splitCourseScheduleFields(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, '|'))
        fields.push_back(field);
    return fields;
}
}

CourseScheduleService_Academician::CourseScheduleService_Academician() {
}

CourseScheduleService_Academician::~CourseScheduleService_Academician() {
}

void CourseScheduleService_Academician::parseGivenCourses(
    const std::vector<std::string>& lines) {
    givenCourseCodes.clear();

    for (const std::string& line : lines) {
        if (line.empty() || line[0] == '#')
            continue;

        const std::vector<std::string> fields = splitCourseScheduleFields(line);
        if (fields.size() >= 5 && fields[4] == academicianId &&
            std::find(givenCourseCodes.begin(), givenCourseCodes.end(), fields[0]) ==
                givenCourseCodes.end())
            givenCourseCodes.push_back(fields[0]);
    }
}

void CourseScheduleService_Academician::loadSchedule(
    std::string id, DataStorageManager& storage) {
    academicianId = id;
    courseList = storage.getCourseList();
    scheduleList = storage.getScheduleList();
    parseGivenCourses(courseList);
}

std::string CourseScheduleService_Academician::getFormattedSchedule() const {
    std::string result;

    for (const std::string& line : scheduleList) {
        if (line.empty() || line[0] == '#')
            continue;

        const std::vector<std::string> fields = splitCourseScheduleFields(line);
        if (fields.size() < 4 ||
            std::find(givenCourseCodes.begin(), givenCourseCodes.end(), fields[0]) ==
                givenCourseCodes.end())
            continue;

        if (!result.empty())
            result += '\n';
        result += fields[0] + " | " + fields[1] + " | " + fields[2] + " | " + fields[3];
    }

    if (result.empty())
        return "No weekly schedule found for taught courses.";
    return result;
}

std::string CourseScheduleService_Academician::getFormattedClassList(
    std::string courseCode, DataStorageManager& storage) const {
    bool courseExists = false;
    const std::vector<std::string> courses = storage.getCourseList();
    for (const std::string& line : courses) {
        if (line.empty() || line[0] == '#')
            continue;
        const std::vector<std::string> fields = splitCourseScheduleFields(line);
        if (!fields.empty() && fields[0] == courseCode) {
            courseExists = true;
            break;
        }
    }
    if (!courseExists)
        return "Course not found.";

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
        return "No active students found in this course.";

    const std::vector<std::string> users = storage.getUsersList();
    std::string result;
    for (const std::string& studentId : enrolledStudentIds) {
        for (const std::string& line : users) {
            if (line.empty() || line[0] == '#')
                continue;
            const std::vector<std::string> fields = splitCourseScheduleFields(line);
            if (fields.size() >= 4 && fields[0] == "STUDENT" && fields[1] == studentId) {
                if (!result.empty())
                    result += '\n';
                result += fields[3] + " (" + studentId + ")";
                break;
            }
        }
    }

    return result.empty() ? "No active students found in this course." : result;
}
