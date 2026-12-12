#include "SemesterGpaService_Student.h"

#include <algorithm>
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
    std::vector<double> weightedTotals;
    std::vector<int> creditTotals;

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

                if (grade != "IP" && grade != "PENDING" && point >= 0.0) {
                    for (const std::string& course : courseList) {
                        if (course.empty() || course[0] == '#')
                            continue;
                        std::stringstream stream(course);
                        std::vector<std::string> fields;
                        std::string field;
                        while (std::getline(stream, field, '|'))
                            fields.push_back(field);

                        // The optional seventh field is the course's semester.
                        if (fields.size() < 7 || fields[0] != code)
                            continue;

                        try {
                            const int credits = std::stoi(fields[2]);
                            if (credits <= 0)
                                break;

                            std::string semester = fields[6];
                            try {
                                semester = std::to_string(std::stoi(semester)) + ". Donem";
                            }
                            catch (...) {
                            }

                            auto position = std::find(semesterNames.begin(),
                                                      semesterNames.end(), semester);
                            if (position == semesterNames.end()) {
                                semesterNames.push_back(semester);
                                weightedTotals.push_back(0.0);
                                creditTotals.push_back(0);
                                position = semesterNames.end() - 1;
                            }
                            const std::size_t index = static_cast<std::size_t>(
                                position - semesterNames.begin());
                            weightedTotals[index] += point * credits;
                            creditTotals[index] += credits;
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

    for (std::size_t i = 0; i < weightedTotals.size(); ++i)
        semesterGpas.push_back(creditTotals[i] == 0 ? 0.0 :
                               weightedTotals[i] / creditTotals[i]);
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
