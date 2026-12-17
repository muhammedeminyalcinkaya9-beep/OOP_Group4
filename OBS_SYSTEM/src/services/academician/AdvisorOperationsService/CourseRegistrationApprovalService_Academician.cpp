#include "CourseRegistrationApprovalService_Academician.h"

#include <algorithm>
#include <sstream>

namespace {
std::vector<std::string> splitRegistrationFields(const std::string& line, char delimiter) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, delimiter))
        fields.push_back(field);
    return fields;
}

bool updatePendingCourse(std::vector<std::string>& rows,
                         const std::string& studentId,
                         const std::string& courseCode,
                         bool approve) {
    for (auto row = rows.begin(); row != rows.end(); ++row) {
        const std::size_t arrow = row->find("->");
        if (arrow == std::string::npos || row->substr(0, arrow) != studentId)
            continue;

        std::vector<std::string> items;
        std::size_t start = arrow + 2;
        while (start < row->size()) {
            const std::size_t end = row->find("->", start);
            items.push_back(row->substr(
                start, end == std::string::npos ? std::string::npos : end - start));
            if (end == std::string::npos)
                break;
            start = end + 2;
        }

        bool hasPendingForCourse = false;
        for (const std::string& item : items) {
            const std::size_t colon = item.rfind(':');
            if (colon != std::string::npos && item.substr(0, colon) == courseCode &&
                item.substr(colon + 1) == "PENDING") {
                hasPendingForCourse = true;
                break;
            }
        }
        if (!hasPendingForCourse)
            return false;

        bool found = false;
        std::string updated = studentId;
        for (std::string item : items) {
            const std::size_t colon = item.rfind(':');
            if (colon != std::string::npos && item.substr(0, colon) == courseCode) {
                const std::string status = item.substr(colon + 1);
                if (status == "PENDING") {
                    found = true;
                    if (approve)
                        item = courseCode + ":IP";
                    else
                        continue;
                } else if (approve) {
                    // Yukseltme / Alttan alinan ders onaylandiginda eski harf kaydini yeni IP kaydiyla degistir
                    continue;
                }
            }
            updated += "->" + item;
        }

        if (!found)
            return false;
        if (updated == studentId)
            rows.erase(row);
        else
            *row = updated;
        return true;
    }
    return false;
}
}

CourseRegistrationApprovalService_Academician::CourseRegistrationApprovalService_Academician() {
}

CourseRegistrationApprovalService_Academician::~CourseRegistrationApprovalService_Academician() {
}

bool CourseRegistrationApprovalService_Academician::isAdvisorOfStudent(
    std::string studentId) const {
    for (const std::string& line : usersList) {
        if (line.empty() || line[0] == '#')
            continue;
        const std::vector<std::string> fields = splitRegistrationFields(line, '|');
        if (fields.size() >= 6 && fields[0] == "STUDENT" &&
            fields[1] == studentId && fields[5] == academicianId)
            return true;
    }
    return false;
}

void CourseRegistrationApprovalService_Academician::parsePendingCourses() {
    pendingCourses.clear();
    for (const std::string& line : enrollmentsList) {
        const std::size_t arrow = line.find("->");
        if (arrow == std::string::npos || line.substr(0, arrow) != targetStudentId)
            continue;

        std::size_t start = arrow + 2;
        while (start < line.size()) {
            const std::size_t end = line.find("->", start);
            const std::string item = line.substr(
                start, end == std::string::npos ? std::string::npos : end - start);
            const std::size_t colon = item.rfind(':');
            if (colon != std::string::npos && item.substr(colon + 1) == "PENDING")
                pendingCourses.push_back(item.substr(0, colon));
            if (end == std::string::npos)
                break;
            start = end + 2;
        }
    }
}

void CourseRegistrationApprovalService_Academician::loadPendingRegistrations(
    std::string id, std::string studentId, DataStorageManager& storage) {
    academicianId = id;
    targetStudentId = studentId;
    usersList = storage.getUsersList();
    enrollmentsList = storage.getEnrollmentsList();
    if (isAdvisorOfStudent(studentId))
        parsePendingCourses();
    else
        pendingCourses.clear();
}

bool CourseRegistrationApprovalService_Academician::approveCourseRegistration(
    std::string studentId, std::string courseCode, DataStorageManager& storage) {
    usersList = storage.getUsersList();
    enrollmentsList = storage.getEnrollmentsList();
    if (academicianId.empty() || !isAdvisorOfStudent(studentId))
        return false;
    targetStudentId = studentId;
    parsePendingCourses();
    if (std::find(pendingCourses.begin(), pendingCourses.end(), courseCode) ==
        pendingCourses.end())
        return false;

    const std::vector<std::string> original = storage.getEnrollmentsList();
    std::vector<std::string> updated = original;
    if (!updatePendingCourse(updated, studentId, courseCode, true))
        return false;
    storage.getEnrollmentsList() = updated;
    if (!storage.updateFile("data/enrollments.txt")) {
        storage.getEnrollmentsList() = original;
        return false;
    }
    enrollmentsList = updated;
    parsePendingCourses();
    return true;
}

bool CourseRegistrationApprovalService_Academician::rejectCourseRegistration(
    std::string studentId, std::string courseCode, DataStorageManager& storage) {
    usersList = storage.getUsersList();
    enrollmentsList = storage.getEnrollmentsList();
    if (academicianId.empty() || !isAdvisorOfStudent(studentId))
        return false;
    targetStudentId = studentId;
    parsePendingCourses();
    if (std::find(pendingCourses.begin(), pendingCourses.end(), courseCode) ==
        pendingCourses.end())
        return false;

    const std::vector<std::string> original = storage.getEnrollmentsList();
    std::vector<std::string> updated = original;
    if (!updatePendingCourse(updated, studentId, courseCode, false))
        return false;
    storage.getEnrollmentsList() = updated;
    if (!storage.updateFile("data/enrollments.txt")) {
        storage.getEnrollmentsList() = original;
        return false;
    }
    enrollmentsList = updated;
    parsePendingCourses();
    return true;
}

const std::vector<std::string>& CourseRegistrationApprovalService_Academician::getPendingCourses() const {
    return pendingCourses;
}

std::string CourseRegistrationApprovalService_Academician::getFormattedPendingRegistrations() const {
    if (pendingCourses.empty())
        return "Onay bekleyen ders kaydi yok.";

    std::string result;
    for (const std::string& course : pendingCourses) {
        if (!result.empty())
            result += '\n';
        result += course;
    }
    return result;
}
