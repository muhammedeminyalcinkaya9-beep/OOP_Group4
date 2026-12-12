#include "StudentAgnoViewerService_Academician.h"

#include <sstream>

StudentAgnoViewerService_Academician::StudentAgnoViewerService_Academician()
    : calculatedAgno(0.0) {
}

StudentAgnoViewerService_Academician::~StudentAgnoViewerService_Academician() {
}

double StudentAgnoViewerService_Academician::letterGradeToPoint(
    std::string grade) const {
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

void StudentAgnoViewerService_Academician::computeAgno() {
    calculatedAgno = 0.0;
    double weightedTotal = 0.0;
    int totalCredits = 0;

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

            if (colon != std::string::npos) {
                const std::string code = item.substr(0, colon);
                const std::string grade = item.substr(colon + 1);
                const double point = letterGradeToPoint(grade);
                if (grade != "IP" && point >= 0.0) {
                    for (const std::string& course : courseList) {
                        std::stringstream stream(course);
                        std::vector<std::string> fields;
                        std::string field;
                        while (std::getline(stream, field, '|'))
                            fields.push_back(field);

                        if (fields.size() >= 3 && fields[0] == code) {
                            try {
                                const int credit = std::stoi(fields[2]);
                                if (credit > 0) {
                                    weightedTotal += point * credit;
                                    totalCredits += credit;
                                }
                            }
                            catch (...) {
                            }
                            break;
                        }
                    }
                }
            }

            if (end == std::string::npos)
                break;
            start = end + 2;
        }
    }

    if (totalCredits > 0)
        calculatedAgno = weightedTotal / totalCredits;
}

double StudentAgnoViewerService_Academician::calculateStudentAgno(
    std::string id, std::string studentId, DataStorageManager& storage) {
    academicianId = id;
    targetStudentId = studentId;
    enrollmentsList = storage.getEnrollmentsList();
    courseList = storage.getCourseList();

    bool isAdvisor = false;
    for (const std::string& line : storage.getUsersList()) {
        std::stringstream stream(line);
        std::vector<std::string> fields;
        std::string field;
        while (std::getline(stream, field, '|'))
            fields.push_back(field);
        if (fields.size() >= 6 && fields[0] == "STUDENT" &&
            fields[1] == studentId && fields[5] == academicianId) {
            isAdvisor = true;
            break;
        }
    }
    if (!isAdvisor) {
        targetStudentId.clear();
        calculatedAgno = 0.0;
        return calculatedAgno;
    }

    computeAgno();
    return calculatedAgno;
}

double StudentAgnoViewerService_Academician::getCalculatedAgno() const {
    return calculatedAgno;
}

std::string StudentAgnoViewerService_Academician::getFormattedStudentAgno() const {
    if (targetStudentId.empty())
        return "Ogrenci secilmedi.";
    return targetStudentId + " AGNO: " + std::to_string(calculatedAgno);
}
