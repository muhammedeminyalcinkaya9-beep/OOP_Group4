#include "SemesterGpaService_Student.h"

#include <algorithm>
#include <map>
#include <sstream>

SemesterGpaService_Student::SemesterGpaService_Student() {
}

SemesterGpaService_Student::~SemesterGpaService_Student() {
}

double SemesterGpaService_Student::letterGradeToPoint(std::string grade) const {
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

void SemesterGpaService_Student::calculateAllSemesters() {
    semesterNames.clear();
    semesterGpas.clear();

    // Student number's first two digits represent the enrollment year.
    // Example: 22xxxx -> 2022-2023 academic year.
    int entryYear = 0;
    try {
        if (studentId.size() < 2)
            return;
        entryYear = 2000 + std::stoi(studentId.substr(0, 2));
    }
    catch (...) {
        return;
    }

    // Key: curriculum semester (1..8)
    // Value: weighted grade total and total course credits.
    std::map<int, std::pair<double, int>> semesterTotals;

    for (const std::string& enrollment : enrollmentsList) {
        const std::size_t arrow = enrollment.find("->");
        if (arrow == std::string::npos || enrollment.substr(0, arrow) != studentId)
            continue;

        std::size_t start = arrow + 2;
        while (start < enrollment.size()) {
            const std::size_t end = enrollment.find("->", start);
            const std::string item = enrollment.substr(
                start, end == std::string::npos ? std::string::npos : end - start);
            const std::size_t colon = item.rfind(':');

            if (colon != std::string::npos) {
                const std::string code = item.substr(0, colon);
                const std::string grade = item.substr(colon + 1);
                const double point = letterGradeToPoint(grade);

                // In-progress and pending courses are not included in DNO.
                if (grade != "IP" && grade != "PENDING" && point >= 0.0) {
                    for (const std::string& course : courseList) {
                        if (course.empty() || course[0] == '#')
                            continue;

                        std::stringstream stream(course);
                        std::vector<std::string> fields;
                        std::string field;
                        while (std::getline(stream, field, '|'))
                            fields.push_back(field);

                        // Field 7 stores the course's curriculum semester.
                        if (fields.size() < 7 || fields[0] != code)
                            continue;

                        try {
                            const int credits = std::stoi(fields[2]);
                            const int semesterNumber = std::stoi(fields[6]);
                            if (credits <= 0 || semesterNumber < 1 || semesterNumber > 8)
                                break;

                            auto& totals = semesterTotals[semesterNumber];
                            totals.first += point * credits;
                            totals.second += credits;
                        }
                        catch (...) {
                        }
                        break;
                    }
                }
            }

            if (end == std::string::npos)
                break;
            start = end + 2;
        }
    }

    // std::map keeps semesters in chronological curriculum order.
    for (const auto& entry : semesterTotals) {
        const int semesterNumber = entry.first;
        const int academicYear = entryYear + (semesterNumber - 1) / 2;
        const bool isFall = (semesterNumber % 2) == 1;

        semesterNames.push_back(
            std::to_string(academicYear) + "-" +
            std::to_string(academicYear + 1) +
            (isFall ? " Fall" : " Spring"));

        const double average = entry.second.second == 0 ? 0.0 :
            entry.second.first / entry.second.second;
        semesterGpas.push_back(average);
    }
}

void SemesterGpaService_Student::loadSemesterGpas(
    std::string id, DataStorageManager& storage) {
    studentId = id;
    enrollmentsList = storage.getEnrollmentsList();
    courseList = storage.getCourseList();
    calculateAllSemesters();
}

double SemesterGpaService_Student::getSemesterGpa(int semesterIndex) const {
    if (semesterIndex < 0 ||
        static_cast<std::size_t>(semesterIndex) >= semesterGpas.size())
        return -1.0;
    return semesterGpas[static_cast<std::size_t>(semesterIndex)];
}

std::string SemesterGpaService_Student::getFormattedSemesterGpas() const {
    if (semesterGpas.empty())
        return "Donem bilgisi kayitli olmadigi icin donem ortalamasi hesaplanamiyor.";

    std::string result;
    for (std::size_t i = 0; i < semesterGpas.size(); ++i) {
        if (!result.empty())
            result += '\n';
        result += semesterNames[i] + ": " + std::to_string(semesterGpas[i]);
    }
    return result;
}
