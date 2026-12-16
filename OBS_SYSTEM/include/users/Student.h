#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>
#include "User.h"
#include "StudentLayer.h"
#include "DataStorageManager.h"

class Student : public User {
private:
    std::string advisorID;
    StudentLayer studentLayer; // Student, StudentLayer'in sahibi (composition)

public:
    Student(std::string aID,
            std::string ID,
            std::string password,
            std::string fullname,
            std::string department);
    ~Student() override;

    std::string getAdvisorID() const;
    void setAdvisorID(const std::string& aID);

    StudentLayer& getStudentLayer();
    const StudentLayer& getStudentLayer() const;

    std::string getRoleName() const override;

    // StudentLayer uzerinden bu ogrencinin (this->ID) islemlerini cagiran metot bildirimleri
    std::string viewGeneralInfo(DataStorageManager& storage, int simYear = 2026);
    std::string viewAcademicCalendar(DataStorageManager& storage);
    std::string viewAdvisorInfo(DataStorageManager& storage);
    std::string viewExamSchedule(DataStorageManager& storage);
    std::string viewCourseSchedule(DataStorageManager& storage);

    std::string viewGrades(DataStorageManager& storage);
    std::string viewGradesByCourse(std::string courseCode, DataStorageManager& storage);
    std::vector<std::string> getActiveCourseCodes(DataStorageManager& storage);
    std::string viewAvailableCourses(DataStorageManager& storage);
    std::string viewPendingCourses(DataStorageManager& storage);
    bool addCourseToSelection(std::string courseCode);
    bool removeCourseFromSelection(std::string courseCode);
    bool submitCourseRegistration(DataStorageManager& storage);
    std::string viewSemesterGpas(DataStorageManager& storage);
    std::string viewTranscript(DataStorageManager& storage);
    double calculateAgno(DataStorageManager& storage);
    std::string viewAttendance(DataStorageManager& storage);

    bool changePassword(std::string oldPassword, std::string newPassword, DataStorageManager& storage);
    void addTodoTask(std::string task);
    bool removeTodoTask(int index);
    std::string viewTodoList() const;
};

#endif // STUDENT_H
