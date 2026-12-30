#include "GradeEnteringService_Academician.h"

#include <cmath>
#include <sstream>

namespace {
std::vector<std::string> splitGradeEnteringFields(const std::string& line, char delimiter) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, delimiter))
        fields.push_back(field);
    return fields;
}

bool isValidLetterGrade(const std::string& grade) {
    return grade == "AA" || grade == "BA" || grade == "BB" || grade == "CB" ||
           grade == "CC" || grade == "DC" || grade == "DD" ||
           grade == "FD" || grade == "FF";
}

bool hasCourseEnrollment(const std::vector<std::string>& rows,
                         const std::string& studentId,
                         const std::string& courseCode) {
    for (const std::string& line : rows) {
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
                item.substr(colon + 1) == "IP")
                return true;
            if (end == std::string::npos)
                break;
            start = end + 2;
        }
    }
    return false;
}
}

GradeEnteringService_Academician::GradeEnteringService_Academician() {
}

GradeEnteringService_Academician::~GradeEnteringService_Academician() {
}

bool GradeEnteringService_Academician::isInstructorOfCourse(std::string courseCode) const {
    for (const std::string& line : courseList) {
        if (line.empty() || line[0] == '#')
            continue;
        const std::vector<std::string> fields = splitGradeEnteringFields(line, '|');
        if (fields.size() >= 5 && fields[0] == courseCode &&
            fields[4] == academicianId)
            return true;
    }
    return false;
}

void GradeEnteringService_Academician::parseCourseGrades() {
    studentIds.clear();
    scores.clear();
    if (selectedCourseCode.empty() || selectedExamType.empty())
        return;

    const std::string section = "[" + selectedCourseCode + ":" + selectedExamType + "]";
    bool inSection = false;
    for (const std::string& line : gradesList) {
        if (!line.empty() && line.front() == '[' && line.back() == ']') {
            inSection = line == section;
            continue;
        }
        if (!inSection || line.empty() || line[0] == '#')
            continue;

        const std::vector<std::string> fields = splitGradeEnteringFields(line, '|');
        if (fields.size() < 2)
            continue;
        try {
            const double score = std::stod(fields[1]);
            if (std::isfinite(score)) {
                studentIds.push_back(fields[0]);
                scores.push_back(score);
            }
        }
        catch (...) {
            continue;
        }
    }
}

void GradeEnteringService_Academician::loadCourseGrades(
    std::string id, std::string courseCode, std::string examType,
    DataStorageManager& storage) {
    academicianId = id;
    courseList = storage.getCourseList();
    gradesList = storage.getGradesList();
    selectedCourseCode = isInstructorOfCourse(courseCode) ? courseCode : std::string();
    selectedExamType = examType;
    parseCourseGrades();
}

bool GradeEnteringService_Academician::enterOrUpdateGrade(
    std::string courseCode, std::string examType, std::string studentId,
    double score, DataStorageManager& storage) {
    courseList = storage.getCourseList();
    if (!std::isfinite(score) || score < 0.0 || score > 100.0 ||
        examType.empty() || !isInstructorOfCourse(courseCode) ||
        !hasCourseEnrollment(storage.getEnrollmentsList(), studentId, courseCode))
        return false;

    std::vector<std::string> updated = storage.getGradesList();
    const std::string section = "[" + courseCode + ":" + examType + "]";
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

    std::ostringstream scoreStream;
    scoreStream << score;
    const std::string record = studentId + "|" + scoreStream.str();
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

    const std::vector<std::string> original = storage.getGradesList();
    storage.getGradesList() = updated;
    if (!storage.updateFile("data/grades.txt")) {
        storage.getGradesList() = original;
        return false;
    }

    gradesList = updated;
    selectedCourseCode = courseCode;
    selectedExamType = examType;
    parseCourseGrades();
    return true;
}

bool GradeEnteringService_Academician::assignLetterGrade(
    std::string studentId, std::string courseCode, std::string letterGrade,
    DataStorageManager& storage) {
    courseList = storage.getCourseList();
    if (!isValidLetterGrade(letterGrade) || !isInstructorOfCourse(courseCode))
        return false;

    std::vector<std::string> updated = storage.getEnrollmentsList();
    for (std::string& line : updated) {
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
                line.replace(start, item.size(), courseCode + ":" + letterGrade);
                const std::vector<std::string> original = storage.getEnrollmentsList();
                storage.getEnrollmentsList() = updated;
                if (!storage.updateFile("data/enrollments.txt")) {
                    storage.getEnrollmentsList() = original;
                    return false;
                }
                return true;
            }
            if (end == std::string::npos)
                break;
            start = end + 2;
        }
    }
    return false;
}

const std::vector<std::string>& GradeEnteringService_Academician::getStudentIds() const {
    return studentIds;
}

const std::vector<double>& GradeEnteringService_Academician::getScores() const {
    return scores;
}

std::string GradeEnteringService_Academician::getFormattedCourseGrades() const {
    if (selectedCourseCode.empty())
        return "You are not authorized to teach this course.";
    if (studentIds.empty())
        return "No grades entered for this exam.";

    std::string result;
    for (std::size_t i = 0; i < studentIds.size(); ++i) {
        if (!result.empty())
            result += '\n';
        result += studentIds[i] + " | " + std::to_string(scores[i]);
    }
    return result;
}
