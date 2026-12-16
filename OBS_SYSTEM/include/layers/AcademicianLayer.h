#ifndef ACADEMICIANLAYER_H
#define ACADEMICIANLAYER_H

#include <string>
#include "DataStorageManager.h"
#include "GeneralOperationsService_Academician.h"
#include "CourseOperationsService_Academician.h"
#include "ExamOperationsService_Academician.h"
#include "AdvisorOperationsService_Academician.h"
#include "UserOperationsService_Academician.h"

class AcademicianLayer {
private:
    GeneralOperationsService_Academician generalOperationsService;
    CourseOperationsService_Academician courseOperationsService;
    ExamOperationsService_Academician examOperationsService;
    AdvisorOperationsService_Academician advisorOperationsService;
    UserOperationsService_Academician userOperationsService;

public:
    AcademicianLayer();
    ~AcademicianLayer();

    // Ana servis erisim metotlari
    GeneralOperationsService_Academician& getGeneralOperationsService();
    CourseOperationsService_Academician& getCourseOperationsService();
    ExamOperationsService_Academician& getExamOperationsService();
    AdvisorOperationsService_Academician& getAdvisorOperationsService();
    UserOperationsService_Academician& getUserOperationsService();

    // GeneralOperationsService_Academician metotlarini cagiran Facade metotlari
    std::string getGeneralInfo(std::string academicianId, DataStorageManager& storage);

    // CourseOperationsService_Academician metotlarini cagiran Facade metotlari
    std::string getAcademicCalendar(DataStorageManager& storage);
    std::string getCourseSchedule(std::string academicianId, DataStorageManager& storage);
    std::string getClassList(std::string courseCode, DataStorageManager& storage);
    std::string getCourseAttendance(std::string academicianId, std::string courseCode, DataStorageManager& storage);
    bool recordOrUpdateAttendance(std::string courseCode,
                                  std::string studentId,
                                  int absenceCount,
                                  DataStorageManager& storage);

    // ExamOperationsService_Academician metotlarini cagiran Facade metotlari
    std::string getExamSchedule(std::string academicianId, DataStorageManager& storage);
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

    // AdvisorOperationsService_Academician metotlarini cagiran Facade metotlari
    std::string getAdvisees(std::string academicianId, DataStorageManager& storage);
    std::string getPendingRegistrations(std::string academicianId,
                                        std::string studentId,
                                        DataStorageManager& storage);
    bool approveCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);
    bool rejectCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);

    // UserOperationsService_Academician metotlarini cagiran Facade metotlari
    bool changePassword(std::string academicianId,
                        std::string oldPassword,
                        std::string newPassword,
                        DataStorageManager& storage);
    void addTodoTask(std::string task);
    bool removeTodoTask(int index);
    std::string getTodoList() const;
};

#endif // ACADEMICIANLAYER_H
