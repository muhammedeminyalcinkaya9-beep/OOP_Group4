#include "StudentTranscriptViewerService_Academician.h"

#include <sstream>

StudentTranscriptViewerService_Academician::StudentTranscriptViewerService_Academician() {
}

StudentTranscriptViewerService_Academician::~StudentTranscriptViewerService_Academician() {
}

void StudentTranscriptViewerService_Academician::parseCompletedCourses(
    const std::vector<std::string>& lines) {
    courseCodes.clear();
    letterGrades.clear();

    for (const std::string& line : lines) {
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
                const std::string grade = item.substr(colon + 1);
                if (grade != "IP") {
                    courseCodes.push_back(item.substr(0, colon));
                    letterGrades.push_back(grade);
                }
            }
            if (end == std::string::npos)
                break;
            start = end + 2;
        }
    }
}

void StudentTranscriptViewerService_Academician::matchCourseCredits(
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

void StudentTranscriptViewerService_Academician::loadStudentTranscript(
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
    if (!isAdvisor)
        targetStudentId.clear();

    parseCompletedCourses(enrollmentsList);
    matchCourseCredits(courseList);
}

std::string StudentTranscriptViewerService_Academician::getFormattedStudentTranscript() const {
    if (targetStudentId.empty())
        return "Bu ogrencinin danismani siz degilsiniz.";
    if (courseCodes.empty())
        return "Ogrenci icin tamamlanmis ders bulunamadi.";

    double weightedTotal = 0.0;
    int totalCredits = 0;
    std::string result;

    for (std::size_t i = 0; i < courseCodes.size(); ++i) {
        if (!result.empty())
            result += '\n';
        const int credit = i < credits.size() ? credits[i] : 0;
        result += courseCodes[i] + " | " + letterGrades[i] + " | " +
                  std::to_string(credit) + " kredi";

        double point = -1.0;
        const std::string& grade = letterGrades[i];
        if (grade == "AA") point = 4.0;
        else if (grade == "BA") point = 3.5;
        else if (grade == "BB") point = 3.0;
        else if (grade == "CB") point = 2.5;
        else if (grade == "CC") point = 2.0;
        else if (grade == "DC") point = 1.5;
        else if (grade == "DD") point = 1.0;
        else if (grade == "FD") point = 0.5;
        else if (grade == "FF") point = 0.0;

        if (point >= 0.0 && credit > 0) {
            weightedTotal += point * credit;
            totalCredits += credit;
        }
    }

    result += "\nAGNO: ";
    result += totalCredits == 0 ? "0.000000" : std::to_string(weightedTotal / totalCredits);
    return result;
}
