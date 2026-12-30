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
    bool fileIsExist(std::string fileName); // Internal helper method to check file existence


public:
    DataStorageManager();
    ~DataStorageManager();
    bool readSelectFile(std::string fileName); // Reads the specified data file into its in-memory vector

    bool updateFile(std::string fileName); // Writes the in-memory vector back to the corresponding file

    // Vector getters (parsing is handled by each respective service)
    std::vector<std::string>& getUsersList();
    std::vector<std::string>& getAttendanceList();
    std::vector<std::string>& getEnrollmentsList();
    std::vector<std::string>& getGradesList();
    std::vector<std::string>& getCourseList();
    std::vector<std::string>& getAcademicCalendarList();
    std::vector<std::string>& getExamScheduleList();
    std::vector<std::string>& getScheduleList();
    std::vector<std::string>& getGradeBoundariesList();  


};

#endif // DATASTORAGEMANAGER_H
