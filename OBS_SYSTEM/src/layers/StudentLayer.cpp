#include "StudentLayer.h"

StudentLayer::StudentLayer() {
}

StudentLayer::~StudentLayer() {
}

GeneralOperationsService_Student& StudentLayer::getGeneralOpsService() {
    return generalOpsService;
}

CourseAndSemesterService_Student& StudentLayer::getCourseAndSemesterService() {
    return courseAndSemesterService;
}

UserService_Student& StudentLayer::getUserService() {
    return userService_Student;
}

std::string StudentLayer::getGeneralInfo(
    std::string studentId, DataStorageManager& storage, int simYear) {
    return generalOpsService.getGeneralInfo(studentId, storage, simYear);
}

std::string StudentLayer::getAcademicCalendar(DataStorageManager& storage) {
    return generalOpsService.getAcademicCalendar(storage);
}

std::string StudentLayer::getAdvisorInfo(std::string studentId, DataStorageManager& storage) {
    return generalOpsService.getAdvisorInfo(studentId, storage);
}

std::string StudentLayer::getExamSchedule(std::string studentId, DataStorageManager& storage) {
    return generalOpsService.getExamSchedule(studentId, storage);
}

std::string StudentLayer::getCourseSchedule(std::string studentId, DataStorageManager& storage) {
    return generalOpsService.getCourseSchedule(studentId, storage);
}

std::string StudentLayer::getGrades(std::string studentId, DataStorageManager& storage) {
    return courseAndSemesterService.getGrades(studentId, storage);
}

std::string StudentLayer::getGradesByCourse(
    std::string studentId, std::string courseCode, DataStorageManager& storage) {
    return courseAndSemesterService.getGradesByCourse(studentId, courseCode, storage);
}

std::vector<std::string> StudentLayer::getActiveCourseCodes(
    std::string studentId, DataStorageManager& storage) {
    return courseAndSemesterService.getActiveCourseCodes(studentId, storage);
}

std::string StudentLayer::getAvailableCourses(std::string studentId, DataStorageManager& storage) {
    return courseAndSemesterService.getAvailableCourses(studentId, storage);
}

std::string StudentLayer::getPendingCourses(std::string studentId, DataStorageManager& storage) {
    return courseAndSemesterService.getPendingCourses(studentId, storage);
}

bool StudentLayer::addCourseToSelection(std::string courseCode) {
    return courseAndSemesterService.addCourseToSelection(courseCode);
}

bool StudentLayer::removeCourseFromSelection(std::string courseCode) {
    return courseAndSemesterService.removeCourseFromSelection(courseCode);
}

bool StudentLayer::submitCourseRegistration(DataStorageManager& storage) {
    return courseAndSemesterService.submitCourseRegistration(storage);
}

std::string StudentLayer::getSemesterGpas(std::string studentId, DataStorageManager& storage) {
    return courseAndSemesterService.getSemesterGpas(studentId, storage);
}

std::string StudentLayer::getTranscript(std::string studentId, DataStorageManager& storage) {
    return courseAndSemesterService.getTranscript(studentId, storage);
}

double StudentLayer::getAgno(std::string studentId, DataStorageManager& storage) {
    return courseAndSemesterService.getAgno(studentId, storage);
}

std::string StudentLayer::getAttendance(std::string studentId, DataStorageManager& storage) {
    return courseAndSemesterService.getAttendance(studentId, storage);
}

bool StudentLayer::changePassword(std::string studentId,
                                  std::string oldPassword,
                                  std::string newPassword,
                                  DataStorageManager& storage) {
    return userService_Student.changePassword(studentId, oldPassword, newPassword, storage);
}

void StudentLayer::addTodoTask(std::string task) {
    userService_Student.addTodoTask(task);
}

bool StudentLayer::removeTodoTask(int index) {
    return userService_Student.removeTodoTask(index);
}

std::string StudentLayer::getTodoList() const {
    return userService_Student.getTodoList();
}
