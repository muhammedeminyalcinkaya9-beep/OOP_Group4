#ifndef ACADEMICIAN_H
#define ACADEMICIAN_H

#include <string>
#include "User.h"
#include "AcademicianLayer.h"
#include "DataStorageManager.h"

class Academician : public User {
private:
    AcademicianLayer academicianLayer; // Academician, AcademicianLayer'in sahibi (composition)

public:
    Academician(std::string ID,
                std::string password,
                std::string fullname,
                std::string department);
    ~Academician() override;

    AcademicianLayer& getAcademicianLayer();
    const AcademicianLayer& getAcademicianLayer() const;

    std::string getRoleName() const override;

    // AcademicianLayer uzerinden bu akademisyenin (this->ID) islemlerini cagiran metot bildirimleri
    std::string viewGeneralInfo(DataStorageManager& storage);
    std::string viewAcademicCalendar(DataStorageManager& storage);
    std::string viewAdvisees(DataStorageManager& storage);
    std::string viewClassList(std::string courseCode, DataStorageManager& storage);
    std::string viewExamSchedule(DataStorageManager& storage);
    std::string viewCourseSchedule(DataStorageManager& storage);

    std::string viewCourseGrades(std::string courseCode, std::string examType, DataStorageManager& storage);
    bool enterOrUpdateGrade(std::string courseCode,
                            std::string examType,
                            std::string studentId,
                            double score,
                            DataStorageManager& storage);
    bool assignLetterGrade(std::string studentId, std::string courseCode, std::string letterGrade, DataStorageManager& storage);
    std::string viewPendingRegistrations(std::string studentId, DataStorageManager& storage);
    bool approveCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);
    bool rejectCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);
    double viewStudentAgno(std::string studentId, DataStorageManager& storage);
    std::string viewStudentTranscript(std::string studentId, DataStorageManager& storage);
    std::string viewCourseAttendance(std::string courseCode, DataStorageManager& storage);
    bool recordOrUpdateAttendance(std::string courseCode,
                                  std::string studentId,
                                  int absenceCount,
                                  DataStorageManager& storage);

    bool changePassword(std::string oldPassword, std::string newPassword, DataStorageManager& storage);
    void addTodoTask(std::string task);
    bool removeTodoTask(int index);
    std::string viewTodoList() const;
};

#endif // ACADEMICIAN_H
