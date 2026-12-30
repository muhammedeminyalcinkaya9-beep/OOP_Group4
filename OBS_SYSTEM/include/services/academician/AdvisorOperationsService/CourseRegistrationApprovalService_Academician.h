#ifndef COURSEREGISTRATIONAPPROVALSERVICE_ACADEMICIAN_H
#define COURSEREGISTRATIONAPPROVALSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Advisor academician views and approves/rejects course registrations submitted by their advisees.
// Data sources: users.txt (advisor's students) + enrollments.txt + courses.txt (quota)
class CourseRegistrationApprovalService_Academician {
private:
    std::string academicianId;                  // Advisor academician ID
    std::string targetStudentId;                // ID of the student whose registration is inspected
    std::vector<std::string> usersList;         // users.txt: students advised by this academician
    std::vector<std::string> enrollmentsList;   // enrollments.txt: student's course enrollments
    std::vector<std::string> pendingCourses;    // Pending course codes awaiting approval

    bool isAdvisorOfStudent(std::string studentId) const;
    void parsePendingCourses();

public:
    CourseRegistrationApprovalService_Academician();
    ~CourseRegistrationApprovalService_Academician();

    void loadPendingRegistrations(std::string academicianId, std::string studentId, DataStorageManager& storage);
    bool approveCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);
    bool rejectCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);
    const std::vector<std::string>& getPendingCourses() const;
    std::string getFormattedPendingRegistrations() const;
};

#endif // COURSEREGISTRATIONAPPROVALSERVICE_ACADEMICIAN_H
