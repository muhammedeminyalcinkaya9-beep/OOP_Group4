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

// Ana servis (Facade): alt servisleri dogrudan nesne olarak tutar (has-a / composition)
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

    // GradeInformationService_Student metotlarini cagiran Facade metotlari
    std::string getGrades(std::string studentId, DataStorageManager& storage);
    std::string getGradesByCourse(std::string studentId, std::string courseCode, DataStorageManager& storage);
    std::vector<std::string> getActiveCourseCodes(std::string studentId, DataStorageManager& storage);

    // CourseRegistrationService_Student metotlarini cagiran Facade metotlari
    std::string getAvailableCourses(std::string studentId, DataStorageManager& storage);
    std::string getPendingCourses(std::string studentId, DataStorageManager& storage);
    bool addCourseToSelection(std::string courseCode);
    bool removeCourseFromSelection(std::string courseCode);
    bool submitCourseRegistration(DataStorageManager& storage);

    // SemesterGpaService_Student metotlarini cagiran Facade metotlari
    std::string getSemesterGpas(std::string studentId, DataStorageManager& storage);

    // TranscriptService_Student metotlarini cagiran Facade metotlari
    std::string getTranscript(std::string studentId, DataStorageManager& storage);
    double getAgno(std::string studentId, DataStorageManager& storage);

    // AttendanceService_Student metotlarini cagiran Facade metotlari
    std::string getAttendance(std::string studentId, DataStorageManager& storage);
};

#endif // COURSEANDSEMESTERSERVICE_STUDENT_H
