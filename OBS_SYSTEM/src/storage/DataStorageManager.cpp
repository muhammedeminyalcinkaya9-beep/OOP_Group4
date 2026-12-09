#include "DataStorageManager.h"

DataStorageManager::DataStorageManager() {
}

DataStorageManager::~DataStorageManager() {
}

bool DataStorageManager::fileIsExist(std::string fileName) {
    return false;
}

bool DataStorageManager::readSelectFile(std::string fileName) {
    return false;
}

bool DataStorageManager::updateFile(std::string fileName) {
    return false;
}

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
