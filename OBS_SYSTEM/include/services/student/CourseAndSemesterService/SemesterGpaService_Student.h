#ifndef SEMESTERGPASERVICE_STUDENT_H
#define SEMESTERGPASERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Semester GPA calculation uses the optional seventh field in courses.txt:
// courseCode|courseName|credit|quota|academicianId|prerequisite|semester
// The student's first two ID digits determine the entry year (22 -> 2022).
// Curriculum semester 1 is the entry year's Fall term; semester 2 is Spring.
// IP and PENDING grades are excluded from the semester average.
class SemesterGpaService_Student {
private:
    std::string studentId;                       // ID of the student whose semester GPA is calculated
    std::vector<std::string> enrollmentsList;    // enrollments.txt
    std::vector<std::string> courseList;         // courses.txt (for credit and curriculum semester)
    std::vector<std::string> semesterNames;      // Academic term names (e.g., "2022-2023 Fall")
    std::vector<double> semesterGpas;            // Semester GPAs aligned with semesterNames

    double letterGradeToPoint(std::string letterGrade) const; // Converts letter grade to 4.0 scale point
    void calculateAllSemesters();                             // Calculates semester GPAs and populates vectors

public:
    SemesterGpaService_Student();
    ~SemesterGpaService_Student();

    void loadSemesterGpas(std::string id, DataStorageManager& storage); // Fetches data and calculates semester GPAs
    double getSemesterGpa(int semesterIndex) const;                     // Returns GPA for a specific semester index
    std::string getFormattedSemesterGpas() const;                       // Returns formatted string for Qt UI display
};

#endif // SEMESTERGPASERVICE_STUDENT_H
