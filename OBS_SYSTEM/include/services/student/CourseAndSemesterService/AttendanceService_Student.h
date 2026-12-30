#ifndef ATTENDANCESERVICE_STUDENT_H
#define ATTENDANCESERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class AttendanceService_Student {
private:
    std::string studentId;                      // ID of the student whose attendance is displayed
    std::vector<std::string> attendanceList;    // Raw lines from attendance.txt ([COURSE] blocks + studentId|count)
    std::vector<std::string> enrollmentsList;   // enrollments.txt: used to find courses taken by the student
    std::vector<std::string> courseCodes;       // Courses taken by the student (e.g., CENG113)
    std::vector<int> absenceCounts;             // Absence counts aligned with courseCodes

    void parseEnrolledCourses(const std::vector<std::string>& enrollmentsList); // Extracts student's course codes
    void parseAttendanceCounts(const std::vector<std::string>& attendanceList); // Finds absence count for each course

public:
    AttendanceService_Student();
    ~AttendanceService_Student();

    void loadAttendance(std::string id, DataStorageManager& storage); // Loads attendance data from storage
    int getAbsenceForCourse(std::string courseCode) const;            // Returns absence count for a single course
    const std::vector<std::string>& getCourseCodes() const;
    const std::vector<int>& getAbsenceCounts() const;
    std::string getFormattedAttendance() const;                       // Returns formatted string for Qt UI display
};

#endif // ATTENDANCESERVICE_STUDENT_H
