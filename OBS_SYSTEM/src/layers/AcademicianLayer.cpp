#include "AcademicianLayer.h"

AcademicianLayer::AcademicianLayer() {
}

AcademicianLayer::~AcademicianLayer() {
}

GeneralOperationsService_Academician& AcademicianLayer::getGeneralOperationsService() {
    return generalOperationsService;
}

CourseOperationsService_Academician& AcademicianLayer::getCourseOperationsService() {
    return courseOperationsService;
}

ExamOperationsService_Academician& AcademicianLayer::getExamOperationsService() {
    return examOperationsService;
}

AdvisorOperationsService_Academician& AcademicianLayer::getAdvisorOperationsService() {
    return advisorOperationsService;
}

UserOperationsService_Academician& AcademicianLayer::getUserOperationsService() {
    return userOperationsService;
}

std::string AcademicianLayer::getGeneralInfo(std::string academicianId, DataStorageManager& storage) {
    return generalOperationsService.getGeneralInfo(academicianId, storage);
}

std::string AcademicianLayer::getAcademicCalendar(DataStorageManager& storage) {
    return courseOperationsService.getAcademicCalendar(storage);
}

std::string AcademicianLayer::getCourseSchedule(std::string academicianId, DataStorageManager& storage) {
    return courseOperationsService.getCourseSchedule(academicianId, storage);
}

std::string AcademicianLayer::getClassList(std::string courseCode, DataStorageManager& storage) {
    return courseOperationsService.getClassList(courseCode, storage);
}

std::string AcademicianLayer::getCourseAttendance(std::string academicianId,
                                                  std::string courseCode,
                                                  DataStorageManager& storage) {
    return courseOperationsService.getCourseAttendance(academicianId, courseCode, storage);
}

bool AcademicianLayer::recordOrUpdateAttendance(std::string courseCode,
                                                std::string studentId,
                                                int absenceCount,
                                                DataStorageManager& storage) {
    return courseOperationsService.recordOrUpdateAttendance(courseCode, studentId, absenceCount, storage);
}

std::string AcademicianLayer::getExamSchedule(std::string academicianId, DataStorageManager& storage) {
    return examOperationsService.getExamSchedule(academicianId, storage);
}

std::string AcademicianLayer::getCourseGrades(std::string academicianId,
                                              std::string courseCode,
                                              std::string examType,
                                              DataStorageManager& storage) {
    return examOperationsService.getCourseGrades(academicianId, courseCode, examType, storage);
}

bool AcademicianLayer::enterOrUpdateGrade(std::string courseCode,
                                          std::string examType,
                                          std::string studentId,
                                          double score,
                                          DataStorageManager& storage) {
    return examOperationsService.enterOrUpdateGrade(courseCode, examType, studentId, score, storage);
}

bool AcademicianLayer::assignLetterGrade(std::string studentId,
                                         std::string courseCode,
                                         std::string letterGrade,
                                         DataStorageManager& storage) {
    return examOperationsService.assignLetterGrade(studentId, courseCode, letterGrade, storage);
}

std::string AcademicianLayer::getAdvisees(std::string academicianId, DataStorageManager& storage) {
    return advisorOperationsService.getAdvisees(academicianId, storage);
}

std::string AcademicianLayer::getPendingRegistrations(std::string academicianId,
                                                      std::string studentId,
                                                      DataStorageManager& storage) {
    return advisorOperationsService.getPendingRegistrations(academicianId, studentId, storage);
}

bool AcademicianLayer::approveCourseRegistration(std::string studentId,
                                                 std::string courseCode,
                                                 DataStorageManager& storage) {
    return advisorOperationsService.approveCourseRegistration(studentId, courseCode, storage);
}

bool AcademicianLayer::rejectCourseRegistration(std::string studentId,
                                                std::string courseCode,
                                                DataStorageManager& storage) {
    return advisorOperationsService.rejectCourseRegistration(studentId, courseCode, storage);
}

bool AcademicianLayer::changePassword(std::string academicianId,
                                      std::string oldPassword,
                                      std::string newPassword,
                                      DataStorageManager& storage) {
    return userOperationsService.changePassword(academicianId, oldPassword, newPassword, storage);
}

void AcademicianLayer::addTodoTask(std::string task) {
    userOperationsService.addTodoTask(task);
}

bool AcademicianLayer::removeTodoTask(int index) {
    return userOperationsService.removeTodoTask(index);
}

std::string AcademicianLayer::getTodoList() const {
    return userOperationsService.getTodoList();
}
