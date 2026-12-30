#ifndef COURSEREGISTRATIONSERVICE_STUDENT_H
#define COURSEREGISTRATIONSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class CourseRegistrationService_Student {
private:
    std::string studentId;                       // ID of the student registering for courses
    std::vector<std::string> courseList;         // courses.txt: courseCode|courseName|credit|quota|academicianId|prerequisite|semester
    std::vector<std::string> enrollmentsList;    // enrollments.txt: student's past/active courses and grades
    std::vector<std::string> availableCourses;   // Eligible courses (prerequisites met, not already passed with AA or active)
    std::vector<std::string> selectedCourses;    // Courses selected this semester (to be submitted for approval)
    std::vector<std::string> pendingCourses;     // Course codes awaiting advisor approval (:PENDING)

    bool checkPrerequisites(std::string prereqField) const; // Checks whether prerequisite course(s) have been passed
    bool checkQuota(std::string courseCode) const;          // Checks whether course quota has available capacity
    bool isAlreadyPassedOrTaken(std::string courseCode) const; // Checks whether already passed with AA or currently enrolled/pending
    void filterAvailableCourses();                          // Populates availableCourses with eligible courses
    void parsePendingCourses();                             // Extracts :PENDING courses from enrollmentsList

public:
    CourseRegistrationService_Student();
    ~CourseRegistrationService_Student();

    void loadAvailableCourses(std::string id, DataStorageManager& storage); // Loads and filters eligible courses
    void loadPendingCourses(std::string id, DataStorageManager& storage);   // Loads courses awaiting approval
    bool addCourseToSelection(std::string courseCode);                      // Adds a course to the selection list
    bool removeCourseFromSelection(std::string courseCode);                 // Removes a course from the selection list
    bool submitRegistration(DataStorageManager& storage);                   // Writes selected courses to enrollments.txt as :PENDING
    const std::vector<std::string>& getAvailableCourses() const;
    const std::vector<std::string>& getSelectedCourses() const;
    const std::vector<std::string>& getPendingCourses() const;
    std::string getFormattedAvailableCourses() const;                       // Returns formatted available courses for Qt UI
    std::string getFormattedPendingCourses() const;                         // Returns formatted pending courses for Qt UI
};

#endif // COURSEREGISTRATIONSERVICE_STUDENT_H
