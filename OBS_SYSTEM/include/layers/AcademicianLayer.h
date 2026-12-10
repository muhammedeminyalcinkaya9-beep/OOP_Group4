#ifndef ACADEMICIANLAYER_H
#define ACADEMICIANLAYER_H

#include <string>
#include "DataStorageManager.h"
#include "GeneralOperationsService_Academician.h"
#include "CourseAndSemesterService_Academician.h"
#include "UserService_Academician.h"

class AcademicianLayer {
private:
    GeneralOperationsService_Academician generalOpsService;
    CourseAndSemesterService_Academician courseAndSemesterService;
    UserService_Academician userService;

public:
    AcademicianLayer();
    ~AcademicianLayer();

    // Ana servis erisim metotlari
    GeneralOperationsService_Academician& getGeneralOpsService();
    CourseAndSemesterService_Academician& getCourseAndSemesterService();
    UserService_Academician& getUserService();

    // GeneralOperationsService_Academician metotlarini cagiran Facade metotlari
    std::string getGeneralInfo(std::string academicianId, DataStorageManager& storage);
    std::string getAcademicCalendar(DataStorageManager& storage);
    std::string getAdvisees(std::string academicianId, DataStorageManager& storage);
    std::string getClassList(std::string courseCode, DataStorageManager& storage);
    std::string getExamSchedule(std::string academicianId, DataStorageManager& storage);
    std::string getCourseSchedule(std::string academicianId, DataStorageManager& storage);

    // CourseAndSemesterService_Academician metotlarini cagiran Facade metotlari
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
    std::string getPendingRegistrations(std::string academicianId,
                                        std::string studentId,
                                        DataStorageManager& storage);
    bool approveCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);
    bool rejectCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);
    double getStudentAgno(std::string academicianId, std::string studentId, DataStorageManager& storage);
    std::string getStudentTranscript(std::string academicianId, std::string studentId, DataStorageManager& storage);
    std::string getCourseAttendance(std::string academicianId, std::string courseCode, DataStorageManager& storage);
    bool recordOrUpdateAttendance(std::string courseCode,
                                  std::string studentId,
                                  int absenceCount,
                                  DataStorageManager& storage);

    // UserService_Academician metotlarini cagiran Facade metotlari
    bool changePassword(std::string academicianId,
                        std::string oldPassword,
                        std::string newPassword,
                        DataStorageManager& storage);
    void addTodoTask(std::string task);
    bool removeTodoTask(int index);
    std::string getTodoList() const;
};

#endif // ACADEMICIANLAYER_H
