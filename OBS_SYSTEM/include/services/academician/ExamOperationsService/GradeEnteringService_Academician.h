#ifndef GRADEENTERINGSERVICE_ACADEMICIAN_H
#define GRADEENTERINGSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Academician enters and updates exam scores (midterm, final, lab, etc.) for their courses.
// Data sources: courses.txt (instructor's courses) + grades.txt ([COURSE:EXAM] blocks)
class GradeEnteringService_Academician {
private:
    std::string academicianId;             // Logged-in academician ID
    std::string selectedCourseCode;        // Course code for grade entry (e.g., CENG113)
    std::string selectedExamType;          // Exam type (midterm, final, lab, quiz, homework)
    std::vector<std::string> courseList;   // Lines from courses.txt (to verify instructor's courses)
    std::vector<std::string> gradesList;   // Lines from grades.txt
    std::vector<std::string> studentIds;   // Enrolled student IDs
    std::vector<double> scores;            // Student scores aligned with studentIds

    bool isInstructorOfCourse(std::string courseCode) const;
    void parseCourseGrades();

public:
    GradeEnteringService_Academician();
    ~GradeEnteringService_Academician();

    void loadCourseGrades(std::string academicianId,
                          std::string courseCode,
                          std::string examType,
                          DataStorageManager& storage);
    bool enterOrUpdateGrade(std::string courseCode,
                            std::string examType,
                            std::string studentId,
                            double score,
                            DataStorageManager& storage);
    bool assignLetterGrade(std::string studentId,
                           std::string courseCode,
                           std::string letterGrade,
                           DataStorageManager& storage);
    const std::vector<std::string>& getStudentIds() const;
    const std::vector<double>& getScores() const;
    std::string getFormattedCourseGrades() const;
};

#endif // GRADEENTERINGSERVICE_ACADEMICIAN_H
