#include "TranscriptService_Student.h"

#include <sstream>

TranscriptService_Student::TranscriptService_Student() {
}

TranscriptService_Student::~TranscriptService_Student() {
}

void TranscriptService_Student::parseCompletedCourses(
    const std::vector<std::string>& lines) {
    courseCodes.clear();
    letterGrades.clear();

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
                const std::string grade = item.substr(colon + 1);
                if (grade != "IP" && letterGradeToPoint(grade) >= 0.0) {
                    // Ders tekrar alındıysa son harf notu geçerli
                    bool found = false;
                    for (std::size_t i = 0; i < courseCodes.size(); ++i) {
                        if (courseCodes[i] == code) {
                            letterGrades[i] = grade;
                            found = true;
                        }
                    }
                    if (!found) {
                        courseCodes.push_back(code);
                        letterGrades.push_back(grade);
                    }
                }
            }

            if (end == std::string::npos)
                break;
            start = end + 2;
        }
    }
}

void TranscriptService_Student::matchCourseCredits(
    const std::vector<std::string>& lines) {
    credits.assign(courseCodes.size(), 0);

    for (const std::string& line : lines) {
        if (line.empty() || line[0] == '#')
            continue;

        std::stringstream stream(line);
        std::vector<std::string> fields;
        std::string field;
        while (std::getline(stream, field, '|'))
            fields.push_back(field);

        if (fields.size() < 3)
            continue;

        for (std::size_t i = 0; i < courseCodes.size(); ++i) {
            if (fields[0] == courseCodes[i]) {
                try {
                    credits[i] = std::stoi(fields[2]);
                }
                catch (...) {
                    credits[i] = 0;
                }
            }
        }
    }
}

double TranscriptService_Student::letterGradeToPoint(std::string grade) const {
    if (grade == "AA") return 4.0;
    if (grade == "BA") return 3.5;
    if (grade == "BB") return 3.0;
    if (grade == "CB") return 2.5;
    if (grade == "CC") return 2.0;
    if (grade == "DC") return 1.5;
    if (grade == "DD") return 1.0;
    if (grade == "FD") return 0.5;
    if (grade == "FF") return 0.0;
    return -1.0;
}

void TranscriptService_Student::loadTranscript(std::string id, DataStorageManager& storage) {
    studentId = id;
    enrollmentsList = storage.getEnrollmentsList();
    courseList = storage.getCourseList();
    parseCompletedCourses(enrollmentsList);
    matchCourseCredits(courseList);
}

double TranscriptService_Student::calculateAgno() const {
    double weightedTotal = 0.0;
    int totalCredits = 0;

    for (std::size_t i = 0; i < courseCodes.size() && i < credits.size(); ++i) {
        const double point = letterGradeToPoint(letterGrades[i]);
        if (point < 0.0 || credits[i] <= 0)
            continue;
        weightedTotal += point * credits[i];
        totalCredits += credits[i];
    }

    return totalCredits == 0 ? 0.0 : weightedTotal / totalCredits;
}

int TranscriptService_Student::getTotalCompletedCredits() const {
    int total = 0;
    for (std::size_t i = 0; i < courseCodes.size() && i < credits.size(); ++i) {
        if (credits[i] > 0 && letterGradeToPoint(letterGrades[i]) >= 1.0)
            total += credits[i];
    }
    return total;
}

std::string TranscriptService_Student::getFormattedTranscript() const {
    if (courseCodes.empty())
        return "No completed courses found.";

    std::string result;
    for (std::size_t i = 0; i < courseCodes.size(); ++i) {
        if (!result.empty())
            result += '\n';
        const int credit = i < credits.size() ? credits[i] : 0;
        result += courseCodes[i] + " | " + letterGrades[i] + " | " +
                  std::to_string(credit) + " credits";
    }

    result += "\nTotal Credits: " + std::to_string(getTotalCompletedCredits());
    result += "\nCGPA: " + std::to_string(calculateAgno());
    return result;
}
