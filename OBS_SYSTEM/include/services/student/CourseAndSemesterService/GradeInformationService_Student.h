#ifndef GRADEINFORMATIONSERVICE_STUDENT_H
#define GRADEINFORMATIONSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class GradeInformationService_Student {
private:
    std::string studentId;                        // ID of the student whose grades are displayed
    std::vector<std::string> gradesList;          // grades.txt: [COURSE:EXAM] blocks + studentId|score
    std::vector<std::string> enrollmentsList;     // enrollments.txt: used to find active (:IP) courses
    std::vector<std::string> currentCourseCodes;  // Courses taken in the current active semester

    void parseCurrentCourses(const std::vector<std::string>& enrollmentsList); // Extracts active (:IP) course codes

public:
    GradeInformationService_Student();
    ~GradeInformationService_Student();

    void loadGrades(std::string id, DataStorageManager& storage);          // Loads active courses and exam scores from storage
    std::string getFormattedGrades() const;                                // Returns all active course scores as formatted text
    std::string getFormattedGradesByCourse(std::string courseCode) const;  // Returns exam scores for a single course
    const std::vector<std::string>& getCurrentCourseCodes() const;
};

#endif // GRADEINFORMATIONSERVICE_STUDENT_H
