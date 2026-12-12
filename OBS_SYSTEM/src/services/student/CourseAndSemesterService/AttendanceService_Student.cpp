#include "AttendanceService_Student.h"

#include <algorithm>
#include <sstream>

AttendanceService_Student::AttendanceService_Student() {
}

AttendanceService_Student::~AttendanceService_Student() {
}

void AttendanceService_Student::parseEnrolledCourses(
    const std::vector<std::string>& lines) {
    courseCodes.clear();
    absenceCounts.clear();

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

            if (colon != std::string::npos) {
                const std::string code = item.substr(0, colon);
                const std::string status = item.substr(colon + 1);
                if (status != "PENDING" &&
                    std::find(courseCodes.begin(), courseCodes.end(), code) == courseCodes.end()) {
                    courseCodes.push_back(code);
                    absenceCounts.push_back(0);
                }
            }

            if (end == std::string::npos)
                break;
            start = end + 2;
        }
    }
}

void AttendanceService_Student::parseAttendanceCounts(
    const std::vector<std::string>& lines) {
    std::string currentCourse;

    for (const std::string& line : lines) {
        if (line.empty() || line[0] == '#')
            continue;

        if (line.front() == '[' && line.back() == ']') {
            currentCourse = line.substr(1, line.size() - 2);
            continue;
        }

        if (currentCourse.empty())
            continue;

        std::stringstream stream(line);
        std::string id;
        std::string countText;
        if (!std::getline(stream, id, '|') || !std::getline(stream, countText) ||
            id != studentId)
            continue;

        const auto course = std::find(courseCodes.begin(), courseCodes.end(), currentCourse);
        if (course == courseCodes.end())
            continue;

        try {
            const int count = std::stoi(countText);
            if (count >= 0)
                absenceCounts[static_cast<std::size_t>(course - courseCodes.begin())] = count;
        }
        catch (...) {
            continue;
        }
    }
}

void AttendanceService_Student::loadAttendance(
    std::string id, DataStorageManager& storage) {
    studentId = id;
    enrollmentsList = storage.getEnrollmentsList();
    attendanceList = storage.getAttendanceList();
    parseEnrolledCourses(enrollmentsList);
    parseAttendanceCounts(attendanceList);
}

int AttendanceService_Student::getAbsenceForCourse(std::string courseCode) const {
    const auto course = std::find(courseCodes.begin(), courseCodes.end(), courseCode);
    if (course == courseCodes.end())
        return -1;
    return absenceCounts[static_cast<std::size_t>(course - courseCodes.begin())];
}

const std::vector<std::string>& AttendanceService_Student::getCourseCodes() const {
    return courseCodes;
}

const std::vector<int>& AttendanceService_Student::getAbsenceCounts() const {
    return absenceCounts;
}

std::string AttendanceService_Student::getFormattedAttendance() const {
    if (courseCodes.empty())
        return "Devamsizlik bilgisi bulunamadi.";

    std::string result;
    for (std::size_t i = 0; i < courseCodes.size(); ++i) {
        if (!result.empty())
            result += '\n';
        result += courseCodes[i] + " | Devamsizlik: " +
                  std::to_string(absenceCounts[i]);
    }
    return result;
}
