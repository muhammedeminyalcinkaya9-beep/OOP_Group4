
#include "DataStorageManager.h"

#include <filesystem>
#include <fstream>
#include <iostream>

// Checks whether the specified file exists
bool DataStorageManager::fileIsExist(std::string fileName) {
    std::ifstream file(fileName);
    return file.good();
}

// Initializes file paths at startup and loads existing data.
DataStorageManager::DataStorageManager() {
    usersFilePath = "data/users.txt";
    attendanceFilePath = "data/attendance.txt";
    enrollmentsFilePath = "data/enrollments.txt";
    gradesFilePath = "data/grades.txt";
    coursesFilePath = "data/courses.txt";
    academicCalendarFilePath = "data/academic_calendar.txt";
    examScheduleFilePath = "data/exam_schedule.txt";
    scheduleFilePath = "data/schedule.txt";
    gradeBoundariesFilePath = "data/grade_boundaries.txt";

    readSelectFile(usersFilePath);
    readSelectFile(attendanceFilePath);
    readSelectFile(enrollmentsFilePath);
    readSelectFile(gradesFilePath);
    readSelectFile(coursesFilePath);
    readSelectFile(academicCalendarFilePath);
    readSelectFile(examScheduleFilePath);
    readSelectFile(scheduleFilePath);
    readSelectFile(gradeBoundariesFilePath);
}

DataStorageManager::~DataStorageManager() {
}

// Loads lines from the selected text file into the corresponding vector.
bool DataStorageManager::readSelectFile(std::string fileName) {
    std::vector<std::string>* selectedList = nullptr;

    if (fileName == usersFilePath)
        selectedList = &usersList;
    else if (fileName == attendanceFilePath)
        selectedList = &attendanceList;
    else if (fileName == enrollmentsFilePath)
        selectedList = &enrollmentsList;
    else if (fileName == gradesFilePath)
        selectedList = &gradesList;
    else if (fileName == coursesFilePath)
        selectedList = &courseList;
    else if (fileName == academicCalendarFilePath)
        selectedList = &academicCalendarList;
    else if (fileName == examScheduleFilePath)
        selectedList = &examScheduleList;
    else if (fileName == scheduleFilePath)
        selectedList = &scheduleList;
    else if (fileName == gradeBoundariesFilePath)
        selectedList = &gradeBoundariesList;
    else
        return false;

    if (!fileIsExist(fileName))
        return false;

    std::ifstream file(fileName);

    if (!file.is_open())
        return false;

    selectedList->clear();

    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        selectedList->push_back(line);
    }

    file.close();

    return true;
}

// Saves vector contents atomically to the text file
bool DataStorageManager::updateFile(std::string fileName) {
    std::vector<std::string>* selectedList = nullptr;

    if (fileName == usersFilePath)
        selectedList = &usersList;
    else if (fileName == attendanceFilePath)
        selectedList = &attendanceList;
    else if (fileName == enrollmentsFilePath)
        selectedList = &enrollmentsList;
    else if (fileName == gradesFilePath)
        selectedList = &gradesList;
    else if (fileName == coursesFilePath)
        selectedList = &courseList;
    else if (fileName == academicCalendarFilePath)
        selectedList = &academicCalendarList;
    else if (fileName == examScheduleFilePath)
        selectedList = &examScheduleList;
    else if (fileName == scheduleFilePath)
        selectedList = &scheduleList;
    else if (fileName == gradeBoundariesFilePath)
        selectedList = &gradeBoundariesList;
    else
        return false;

    const std::string tempFileName = fileName + ".tmp";
    std::ofstream file(tempFileName, std::ios::out | std::ios::trunc);

    if (!file.is_open())
        return false;

    for (const std::string& line : *selectedList) {
        file << line << '\n';
    }

    file.flush();
    const bool writeOk = file.good();
    file.close();

    if (!writeOk || file.fail()) {
        std::error_code removeEc;
        std::filesystem::remove(tempFileName, removeEc);
        return false;
    }

    std::error_code renameEc;
    std::filesystem::rename(tempFileName, fileName, renameEc);
    if (renameEc) {
        std::error_code removeEc;
        std::filesystem::remove(tempFileName, removeEc);
        return false;
    }

    return true;
}

// Data list accessors
std::vector<std::string>& DataStorageManager::getUsersList() {
    return usersList;
}

std::vector<std::string>& DataStorageManager::getAttendanceList() {
    return attendanceList;
}

std::vector<std::string>& DataStorageManager::getEnrollmentsList() {
    return enrollmentsList;
}

std::vector<std::string>& DataStorageManager::getGradesList() {
    return gradesList;
}

std::vector<std::string>& DataStorageManager::getCourseList() {
    return courseList;
}

std::vector<std::string>& DataStorageManager::getAcademicCalendarList() {
    return academicCalendarList;
}

std::vector<std::string>& DataStorageManager::getExamScheduleList() {
    return examScheduleList;
}

std::vector<std::string>& DataStorageManager::getScheduleList() {
    return scheduleList;
}
std::vector<std::string>& DataStorageManager::getGradeBoundariesList() {
    return gradeBoundariesList;
}