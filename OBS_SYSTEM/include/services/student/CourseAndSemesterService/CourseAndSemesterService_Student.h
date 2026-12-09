#ifndef COURSEANDSEMESTERSERVICE_STUDENT_H
#define COURSEANDSEMESTERSERVICE_STUDENT_H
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
};

#endif // COURSEANDSEMESTERSERVICE_STUDENT_H
