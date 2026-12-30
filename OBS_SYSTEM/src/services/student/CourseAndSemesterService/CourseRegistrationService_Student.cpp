#include "CourseRegistrationService_Student.h"

#include <algorithm>
#include <sstream>

namespace {
std::vector<std::string> splitCourseFields(const std::string& line, char delimiter) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, delimiter))
        fields.push_back(field);
    return fields;
}

bool isPassingGrade(const std::string& grade) {
    return grade == "AA" || grade == "BA" || grade == "BB" || grade == "CB" ||
           grade == "CC" || grade == "DC" || grade == "DD";
}
    std::string findPrerequisiteField(const std::vector<std::string>& courses,
                                    const std::string& courseCode) {
    for (const std::string& line : courses) {
        const std::vector<std::string> fields = splitCourseFields(line, '|');
        if (fields.size() >= 6 && fields[0] == courseCode)
            return fields[5];
    }
    return "";
}
}

CourseRegistrationService_Student::CourseRegistrationService_Student() {
}

CourseRegistrationService_Student::~CourseRegistrationService_Student() {
}

bool CourseRegistrationService_Student::checkPrerequisites(std::string prereqField) const {
    if (prereqField.empty() || prereqField == "NONE")
        return true;

    std::stringstream stream(prereqField);
    std::string prerequisite;
    while (std::getline(stream, prerequisite, ',')) {
        bool passed = false;
        for (const std::string& line : enrollmentsList) {
            const std::size_t arrow = line.find("->");
            if (arrow == std::string::npos || line.substr(0, arrow) != studentId)
                continue;

            std::size_t start = arrow + 2;
            while (start < line.size()) {
                const std::size_t end = line.find("->", start);
                const std::string item = line.substr(
                    start, end == std::string::npos ? std::string::npos : end - start);
                const std::size_t colon = item.rfind(':');
                if (colon != std::string::npos && item.substr(0, colon) == prerequisite &&
                    isPassingGrade(item.substr(colon + 1))) {
                    passed = true;
                    break;
                }
                if (end == std::string::npos)
                    break;
                start = end + 2;
            }
            if (passed)
                break;
        }
        if (!passed)
            return false;
    }
    return true;
}

bool CourseRegistrationService_Student::checkQuota(std::string courseCode) const {
    int quota = -1;
    for (const std::string& line : courseList) {
        const std::vector<std::string> fields = splitCourseFields(line, '|');
        if (fields.size() >= 4 && fields[0] == courseCode) {
            try {
                quota = std::stoi(fields[3]);
            }
            catch (...) {
                return false;
            }
            break;
        }
    }
    if (quota < 0)
        return false;

    int enrolledCount = 0;
    for (const std::string& line : enrollmentsList) {
        const std::size_t arrow = line.find("->");
        if (arrow == std::string::npos)
            continue;
        std::size_t start = arrow + 2;
        while (start < line.size()) {
            const std::size_t end = line.find("->", start);
            const std::string item = line.substr(
                start, end == std::string::npos ? std::string::npos : end - start);
            const std::size_t colon = item.rfind(':');
            if (colon != std::string::npos && item.substr(0, colon) == courseCode &&
                (item.substr(colon + 1) == "IP" || item.substr(colon + 1) == "PENDING"))
                ++enrolledCount;
            if (end == std::string::npos)
                break;
            start = end + 2;
        }
    }
    return enrolledCount < quota;
}

bool CourseRegistrationService_Student::isAlreadyPassedOrTaken(
    std::string courseCode) const {
    std::string latestGrade;
    for (const std::string& line : enrollmentsList) {
        const std::size_t arrow = line.find("->");
        if (arrow == std::string::npos || line.substr(0, arrow) != studentId)
            continue;

        std::size_t start = arrow + 2;
        while (start < line.size()) {
            const std::size_t end = line.find("->", start);
            const std::string item = line.substr(
                start, end == std::string::npos ? std::string::npos : end - start);
            const std::size_t colon = item.rfind(':');
            if (colon != std::string::npos && item.substr(0, colon) == courseCode) {
                latestGrade = item.substr(colon + 1);
            }
            if (end == std::string::npos)
                break;
            start = end + 2;
        }
    }
    // Cannot re-select if currently active (IP), awaiting approval (PENDING), or passed with AA.
    // Failed courses (FF/FD) and passed courses below AA (grade improvement) remain selectable.
    return latestGrade == "IP" || latestGrade == "PENDING" || latestGrade == "AA";
}

void CourseRegistrationService_Student::filterAvailableCourses() {
    availableCourses.clear();
    for (const std::string& line : courseList) {
        if (line.empty() || line[0] == '#')
            continue;
        const std::vector<std::string> fields = splitCourseFields(line, '|');
        if (fields.size() < 6 || fields[0] == "courseCode")
            continue;
        if (isAlreadyPassedOrTaken(fields[0]) || !checkQuota(fields[0]) || !checkPrerequisites(fields[5]))
            continue;
        availableCourses.push_back(line);
    }
}

void CourseRegistrationService_Student::parsePendingCourses() {
    pendingCourses.clear();
    for (const std::string& line : enrollmentsList) {
        const std::size_t arrow = line.find("->");
        if (arrow == std::string::npos || line.substr(0, arrow) != studentId)
            continue;

        std::size_t start = arrow + 2;
        while (start < line.size()) {
            const std::size_t end = line.find("->", start);
            const std::string item = line.substr(
                start, end == std::string::npos ? std::string::npos : end - start);
            const std::size_t colon = item.rfind(':');
            if (colon != std::string::npos && item.substr(colon + 1) == "PENDING") {
                const std::string code = item.substr(0, colon);
                if (std::find(pendingCourses.begin(), pendingCourses.end(), code) ==
                    pendingCourses.end())
                    pendingCourses.push_back(code);
            }
            if (end == std::string::npos)
                break;
            start = end + 2;
        }
    }
}

void CourseRegistrationService_Student::loadAvailableCourses(
    std::string id, DataStorageManager& storage) {
    studentId = id;
    courseList = storage.getCourseList();
    enrollmentsList = storage.getEnrollmentsList();
    selectedCourses.clear();
    filterAvailableCourses();
    parsePendingCourses();
}

void CourseRegistrationService_Student::loadPendingCourses(
    std::string id, DataStorageManager& storage) {
    studentId = id;
    enrollmentsList = storage.getEnrollmentsList();
    parsePendingCourses();
}

bool CourseRegistrationService_Student::addCourseToSelection(std::string courseCode) {
    const bool available = std::any_of(availableCourses.begin(), availableCourses.end(),
        [&courseCode](const std::string& line) {
            const std::vector<std::string> fields = splitCourseFields(line, '|');
            return !fields.empty() && fields[0] == courseCode;
        });
    if (!available || std::find(selectedCourses.begin(), selectedCourses.end(), courseCode) !=
                          selectedCourses.end())
        return false;

    selectedCourses.push_back(courseCode);
    return true;
}

bool CourseRegistrationService_Student::removeCourseFromSelection(std::string courseCode) {
    const auto selected = std::find(selectedCourses.begin(), selectedCourses.end(), courseCode);
    if (selected == selectedCourses.end())
        return false;
    selectedCourses.erase(selected);
    return true;
}

bool CourseRegistrationService_Student::submitRegistration(DataStorageManager& storage) {
    if (studentId.empty() || selectedCourses.empty())
        return false;

    std::vector<std::string> updatedEnrollments = storage.getEnrollmentsList();
    auto studentRow = std::find_if(updatedEnrollments.begin(), updatedEnrollments.end(),
        [this](const std::string& line) {
            const std::size_t arrow = line.find("->");
            return arrow != std::string::npos && line.substr(0, arrow) == studentId;
        });

    std::string newRow = studentId;
    for (const std::string& code : selectedCourses) {
        if (isAlreadyPassedOrTaken(code) || !checkQuota(code) ||
    !checkPrerequisites(findPrerequisiteField(courseList, code)))
            return false;
        newRow += "->" + code + ":PENDING";
    }

    if (studentRow == updatedEnrollments.end())
        updatedEnrollments.push_back(newRow);
    else
        *studentRow += newRow.substr(studentId.size());

    const std::vector<std::string> original = storage.getEnrollmentsList();
    storage.getEnrollmentsList() = updatedEnrollments;
    if (!storage.updateFile("data/enrollments.txt")) {
        storage.getEnrollmentsList() = original;
        return false;
    }

    enrollmentsList = updatedEnrollments;
    selectedCourses.clear();
    filterAvailableCourses();
    parsePendingCourses();
    return true;
}

const std::vector<std::string>& CourseRegistrationService_Student::getAvailableCourses() const {
    return availableCourses;
}

const std::vector<std::string>& CourseRegistrationService_Student::getSelectedCourses() const {
    return selectedCourses;
}

const std::vector<std::string>& CourseRegistrationService_Student::getPendingCourses() const {
    return pendingCourses;
}

std::string CourseRegistrationService_Student::getFormattedAvailableCourses() const {
    if (availableCourses.empty())
        return "No eligible courses found.";

    std::string result;
    for (const std::string& line : availableCourses) {
        const std::vector<std::string> fields = splitCourseFields(line, '|');
        if (fields.size() < 4)
            continue;
        if (!result.empty())
            result += '\n';
        result += fields[0] + " - " + fields[1] + " (" + fields[2] + " credits)";
    }
    return result;
}

std::string CourseRegistrationService_Student::getFormattedPendingCourses() const {
    if (pendingCourses.empty())
        return "No pending courses found.";

    std::string result;
    for (const std::string& code : pendingCourses) {
        if (!result.empty())
            result += '\n';
        result += code;
    }
    return result;
}
