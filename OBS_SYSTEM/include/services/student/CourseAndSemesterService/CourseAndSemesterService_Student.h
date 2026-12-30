#ifndef COURSEANDSEMESTERSERVICE_STUDENT_H
#define COURSEANDSEMESTERSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"
#include "GradeInformationService_Student.h"
#include "CourseRegistrationService_Student.h"
#include "SemesterGpaService_Student.h"
#include "TranscriptService_Student.h"
#include "AttendanceService_Student.h"

// Main service (Facade): holds sub-services directly as member objects (has-a / composition)
class CourseAndSemesterService_Student {
private:
    GradeInformationService_Student gradeInfoService;
    CourseRegistrationService_Student courseRegistrationService;
    SemesterGpaService_Student semesterGpaService;
    TranscriptService_Student transcriptService;
    AttendanceService_Student attendanceService;

public:
    CourseAndSemesterService_Student();
    ~CourseAndSemesterService_Student();

    // Facade methods delegating to GradeInformationService_Student
    std::string getGrades(std::string studentId, DataStorageManager& storage);
    std::string getGradesByCourse(std::string studentId, std::string courseCode, DataStorageManager& storage);
    std::vector<std::string> getActiveCourseCodes(std::string studentId, DataStorageManager& storage);

    // Facade methods delegating to CourseRegistrationService_Student
    std::string getAvailableCourses(std::string studentId, DataStorageManager& storage);
    std::string getPendingCourses(std::string studentId, DataStorageManager& storage);
    bool addCourseToSelection(std::string courseCode);
    bool removeCourseFromSelection(std::string courseCode);
    bool submitCourseRegistration(DataStorageManager& storage);

    // Facade methods delegating to SemesterGpaService_Student
    std::string getSemesterGpas(std::string studentId, DataStorageManager& storage);

    // Facade methods delegating to TranscriptService_Student
    std::string getTranscript(std::string studentId, DataStorageManager& storage);
    double getAgno(std::string studentId, DataStorageManager& storage);

    // Facade methods delegating to AttendanceService_Student
    std::string getAttendance(std::string studentId, DataStorageManager& storage);
};

#endif // COURSEANDSEMESTERSERVICE_STUDENT_H
