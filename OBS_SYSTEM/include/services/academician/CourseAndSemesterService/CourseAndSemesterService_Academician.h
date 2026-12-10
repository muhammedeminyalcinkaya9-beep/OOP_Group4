#ifndef COURSEANDSEMESTERSERVICE_ACADEMICIAN_H
#define COURSEANDSEMESTERSERVICE_ACADEMICIAN_H

#include <string>
#include "DataStorageManager.h"
#include "GradeService_Academician.h"
#include "CourseRegistrationApprovalService_Academician.h"
#include "StudentAgnoViewerService_Academician.h"
#include "StudentTranscriptViewerService_Academician.h"
#include "AttendanceService_Academician.h"

// Ana servis (Facade): akademisyenin ders ve donem alt servislerini dogrudan nesne olarak tutar
class CourseAndSemesterService_Academician {
private:
    GradeService_Academician gradeService;
    CourseRegistrationApprovalService_Academician courseRegistrationApprovalService;
    StudentAgnoViewerService_Academician studentAgnoViewerService;
    StudentTranscriptViewerService_Academician studentTranscriptViewerService;
    AttendanceService_Academician attendanceService;

public:
    CourseAndSemesterService_Academician();
    ~CourseAndSemesterService_Academician();

    // GradeService_Academician metotlarini cagiran Facade metotlari
    std::string getCourseGrades(std::string academicianId,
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

    // CourseRegistrationService_Academician metotlarini cagiran Facade metotlari
    std::string getPendingRegistrations(std::string academicianId,
                                        std::string studentId,
                                        DataStorageManager& storage);
    bool approveCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);
    bool rejectCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);

    // AgnoService_Academician metotlarini cagiran Facade metotlari
    double getStudentAgno(std::string academicianId, std::string studentId, DataStorageManager& storage);

    // TranscriptService_Academician metotlarini cagiran Facade metotlari
    std::string getStudentTranscript(std::string academicianId, std::string studentId, DataStorageManager& storage);

    // AttendanceService_Academician metotlarini cagiran Facade metotlari
    std::string getCourseAttendance(std::string academicianId, std::string courseCode, DataStorageManager& storage);
    bool recordOrUpdateAttendance(std::string courseCode,
                                  std::string studentId,
                                  int absenceCount,
                                  DataStorageManager& storage);
};

#endif // COURSEANDSEMESTERSERVICE_ACADEMICIAN_H
