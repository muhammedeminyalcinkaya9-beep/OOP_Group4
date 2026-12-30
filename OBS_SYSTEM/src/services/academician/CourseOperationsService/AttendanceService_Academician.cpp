#include "AttendanceService_Academician.h"

#include <algorithm>
#include <cstddef>
#include <sstream>

namespace {
std::vector<std::string> splitAttendanceFields(const std::string& line, char delimiter) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, delimiter))
        fields.push_back(field);
    return fields;
}
}

AttendanceService_Academician::AttendanceService_Academician() {
}

AttendanceService_Academician::~AttendanceService_Academician() {
}

bool AttendanceService_Academician::isInstructorOfCourse(
    std::string courseCode, const std::vector<std::string>& courses) const {
    for (const std::string& line : courses) {
        if (line.empty() || line[0] == '#')
            continue;
        const std::vector<std::string> fields = splitAttendanceFields(line, '|');
        if (fields.size() >= 5 && fields[0] == courseCode &&
            fields[4] == academicianId)
            return true;
    }
    return false;
}

void AttendanceService_Academician::parseCourseAttendance(
    const std::vector<std::string>& lines) {
    studentIds.clear();
    absenceCounts.clear();
    std::string currentCourse;

    for (const std::string& line : lines) {
        if (line.empty() || line[0] == '#')
            continue;
        if (line.front() == '[' && line.back() == ']') {
            currentCourse = line.substr(1, line.size() - 2);
            continue;
        }
        if (currentCourse != selectedCourseCode)
            continue;

        const std::vector<std::string> fields = splitAttendanceFields(line, '|');
        if (fields.size() < 2)
            continue;
        try {
            const int count = std::stoi(fields[1]);
            if (count < 0)
                continue;
            const auto existing = std::find(studentIds.begin(), studentIds.end(), fields[0]);
            if (existing == studentIds.end()) {
                studentIds.push_back(fields[0]);
                absenceCounts.push_back(count);
            }
            else {
                absenceCounts[static_cast<std::size_t>(existing - studentIds.begin())] = count;
            }
        }
        catch (...) {
            continue;
        }
    }
}

void AttendanceService_Academician::loadCourseAttendance(
    std::string id, std::string courseCode, DataStorageManager& storage) {
    academicianId = id;
    attendanceList = storage.getAttendanceList();
    selectedCourseCode = isInstructorOfCourse(courseCode, storage.getCourseList())
                             ? courseCode : std::string();
    parseCourseAttendance(attendanceList);
}

bool AttendanceService_Academician::recordOrUpdateAttendance(
    std::string courseCode, std::string studentId, int absenceCount,
    DataStorageManager& storage) {
    if (absenceCount < 0 || absenceCount > 42 ||
        !isInstructorOfCourse(courseCode, storage.getCourseList()))
        return false;

    bool studentTakesCourse = false;
    for (const std::string& line : storage.getEnrollmentsList()) {
        const std::size_t arrow = line.find("->");
        if (arrow == std::string::npos || line.substr(0, arrow) != studentId)
            continue;
        std::size_t start = arrow + 2;
        while (start < line.size()) {
            const std::size_t end = line.find("->", start);
            const std::string item = line.substr(
                start, end == std::string::npos ? std::string::npos : end - start);
            const std::size_t colon = item.rfind(':');
            if (colon != std::string::npos && item.substr(0, colon) == courseCode &&
                item.substr(colon + 1) == "IP") {
                studentTakesCourse = true;
                break;
            }
            if (end == std::string::npos)
                break;
            start = end + 2;
        }
        break;
    }
    if (!studentTakesCourse)
        return false;

    std::vector<std::string> updated = storage.getAttendanceList();
    const std::string section = "[" + courseCode + "]";
    std::size_t sectionStart = updated.size();
    std::size_t sectionEnd = updated.size();
    for (std::size_t i = 0; i < updated.size(); ++i) {
        if (updated[i] == section) {
            sectionStart = i;
            sectionEnd = i + 1;
            while (sectionEnd < updated.size() &&
                   (updated[sectionEnd].empty() || updated[sectionEnd][0] != '['))
                ++sectionEnd;
            break;
        }
    }

    const std::string record = studentId + "|" + std::to_string(absenceCount);
    if (sectionStart == updated.size()) {
        if (!updated.empty() && !updated.back().empty())
            updated.push_back("");
        updated.push_back(section);
        updated.push_back(record);
    }
    else {
        bool replaced = false;
        for (std::size_t i = sectionStart + 1; i < sectionEnd; ++i) {
            const std::size_t separator = updated[i].find('|');
            if (separator != std::string::npos && updated[i].substr(0, separator) == studentId) {
                updated[i] = record;
                replaced = true;
                break;
            }
        }
        if (!replaced)
            updated.insert(updated.begin() + static_cast<std::ptrdiff_t>(sectionEnd), record);
    }

    const std::vector<std::string> original = storage.getAttendanceList();
    storage.getAttendanceList() = updated;
    if (!storage.updateFile("data/attendance.txt")) {
        storage.getAttendanceList() = original;
        return false;
    }

    attendanceList = updated;
    selectedCourseCode = courseCode;
    parseCourseAttendance(attendanceList);
    return true;
}

const std::vector<std::string>& AttendanceService_Academician::getStudentIds() const {
    return studentIds;
}

const std::vector<int>& AttendanceService_Academician::getAbsenceCounts() const {
    return absenceCounts;
}

std::string AttendanceService_Academician::getFormattedCourseAttendance() const {
    if (selectedCourseCode.empty())
        return "You are not authorized to teach this course.";
    if (studentIds.empty())
        return "No attendance records found for this course.";

    std::string result;
    for (std::size_t i = 0; i < studentIds.size(); ++i) {
        if (!result.empty())
            result += '\n';
        result += studentIds[i] + " | Absence: " + std::to_string(absenceCounts[i]);
    }
    return result;
}
