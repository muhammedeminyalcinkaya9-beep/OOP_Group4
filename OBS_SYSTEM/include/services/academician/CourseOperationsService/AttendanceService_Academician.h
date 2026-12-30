#ifndef ATTENDANCESERVICE_ACADEMICIAN_H
#define ATTENDANCESERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Academician enters and updates student absence counts for the courses they teach.
// Data sources: courses.txt (instructor's courses) + attendance.txt ([COURSE] blocks)
class AttendanceService_Academician {
private:
    std::string academicianId;                  // Logged-in academician ID
    std::string selectedCourseCode;             // Course code for attendance entry
    std::vector<std::string> attendanceList;    // Raw lines from attendance.txt
    std::vector<std::string> studentIds;        // Enrolled student IDs
    std::vector<int> absenceCounts;             // Absence counts aligned with studentIds

    bool isInstructorOfCourse(std::string courseCode, const std::vector<std::string>& courseList) const;
    void parseCourseAttendance(const std::vector<std::string>& attendanceList);

public:
    AttendanceService_Academician();
    ~AttendanceService_Academician();

    void loadCourseAttendance(std::string academicianId, std::string courseCode, DataStorageManager& storage);
    bool recordOrUpdateAttendance(std::string courseCode,
                                  std::string studentId,
                                  int absenceCount,
                                  DataStorageManager& storage);
    const std::vector<std::string>& getStudentIds() const;
    const std::vector<int>& getAbsenceCounts() const;
    std::string getFormattedCourseAttendance() const;
};

#endif // ATTENDANCESERVICE_ACADEMICIAN_H
