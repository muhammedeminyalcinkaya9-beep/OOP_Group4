#ifndef DATASTORAGEMANAGER_H
#define DATASTORAGEMANAGER_H
#include <string>
#include <vector>

class DataStorageManager {
private:
    std::string usersFilePath;
    std::string attendanceFilePath;
    std::string enrollmentsFilePath;
    std::string gradesFilePath;
    std::string coursesFilePath;
    std::string academicCalendarFilePath;
    std::string examScheduleFilePath;
    std::string scheduleFilePath;
    std::string gradeBoundariesFilePath;

    std::vector<std::string> usersList;
    std::vector<std::string> attendanceList;
    std::vector<std::string> enrollmentsList;
    std::vector<std::string> gradesList;
    std::vector<std::string> courseList;
    std::vector<std::string> academicCalendarList;
    std::vector<std::string> examScheduleList;
    std::vector<std::string> scheduleList;
    std::vector<std::string> gradeBoundariesList;
    bool fileIsExist(std::string fileName);// class içi helper method dışarıdan çağrılmaz


public:
    DataStorageManager();
    ~DataStorageManager();
    bool readSelectFile(std::string fileName);// istenen dosya eğer varsa direk verilir yoksa okuma yapar

    bool updateFile(std::string fileName);// write metodu aynı zmanda action anında ekliceğin bişi varsa yamzmalısn

    //vectorelri getler !!!parse işelmi istenen servisde yapıclak
    std::vector<std::string>& getUsersList();
    std::vector<std::string>& getAttendanceList();// bunalrın içine filesexist koymalasın
    std::vector<std::string>& getEnrollmentsList();
    std::vector<std::string>& getGradesList();
    std::vector<std::string>& getCourseList();
    std::vector<std::string>& getAcademicCalendarList();
    std::vector<std::string>& getExamScheduleList();
    std::vector<std::string>& getScheduleList();
    std::vector<std::string>& getGradeBoundariesList();  


};

#endif // DATASTORAGEMANAGER_H
