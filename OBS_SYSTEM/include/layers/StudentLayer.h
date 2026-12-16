#ifndef STUDENTLAYER_H
#define STUDENTLAYER_H

#include <string>
#include <vector>
#include "DataStorageManager.h"
#include "GeneralOperationsService_Student.h"
#include "CourseAndSemesterService_Student.h"
#include "UserService_Student.h"

class StudentLayer {
private:
    GeneralOperationsService_Student generalOpsService;
    CourseAndSemesterService_Student courseAndSemesterService;
    UserService_Student userService_Student;

public:
    StudentLayer();
    ~StudentLayer();

    // Ana servis erisim metotlari
    GeneralOperationsService_Student& getGeneralOpsService();
    CourseAndSemesterService_Student& getCourseAndSemesterService();
    UserService_Student& getUserService();

    // GeneralOperationsService_Student metotlarini cagiran Facade metotlari
    std::string getGeneralInfo(std::string studentId, DataStorageManager& storage, int simYear = 2026);
    std::string getAcademicCalendar(DataStorageManager& storage);
    std::string getAdvisorInfo(std::string studentId, DataStorageManager& storage);
    std::string getExamSchedule(std::string studentId, DataStorageManager& storage);
    std::string getCourseSchedule(std::string studentId, DataStorageManager& storage);

    // CourseAndSemesterService_Student metotlarini cagiran Facade metotlari
    std::string getGrades(std::string studentId, DataStorageManager& storage);
    std::string getGradesByCourse(std::string studentId, std::string courseCode, DataStorageManager& storage);
    std::vector<std::string> getActiveCourseCodes(std::string studentId, DataStorageManager& storage);
    std::string getAvailableCourses(std::string studentId, DataStorageManager& storage);
    std::string getPendingCourses(std::string studentId, DataStorageManager& storage);
    bool addCourseToSelection(std::string courseCode);
    bool removeCourseFromSelection(std::string courseCode);
    bool submitCourseRegistration(DataStorageManager& storage);
    std::string getSemesterGpas(std::string studentId, DataStorageManager& storage);
    std::string getTranscript(std::string studentId, DataStorageManager& storage);
    double getAgno(std::string studentId, DataStorageManager& storage);
    std::string getAttendance(std::string studentId, DataStorageManager& storage);

    // UserService_Student metotlarini cagiran Facade metotlari
    bool changePassword(std::string studentId,
                        std::string oldPassword,
                        std::string newPassword,
                        DataStorageManager& storage);
    void addTodoTask(std::string task);
    bool removeTodoTask(int index);
    std::string getTodoList() const;
};

#endif // STUDENTLAYER_H
