#include "Academician.h"

Academician::Academician(std::string ID,
                         std::string password,
                         std::string fullname,
                         std::string department)
    : User(ID, password, fullname, department) {
}

Academician::~Academician() {
}

AcademicianLayer& Academician::getAcademicianLayer() {
    return academicianLayer;
}

const AcademicianLayer& Academician::getAcademicianLayer() const {
    return academicianLayer;
}

std::string Academician::getRoleName() const {
    return "ACADEMICIAN";
}

std::string Academician::viewGeneralInfo(DataStorageManager& storage) {
    return academicianLayer.getGeneralInfo(ID, storage);
}

std::string Academician::viewAcademicCalendar(DataStorageManager& storage) {
    return academicianLayer.getAcademicCalendar(storage);
}

std::string Academician::viewAdvisees(DataStorageManager& storage) {
    return academicianLayer.getAdvisees(ID, storage);
}

std::string Academician::viewClassList(std::string courseCode, DataStorageManager& storage) {
    return academicianLayer.getClassList(courseCode, storage);
}

std::string Academician::viewExamSchedule(DataStorageManager& storage) {
    return academicianLayer.getExamSchedule(ID, storage);
}

std::string Academician::viewCourseSchedule(DataStorageManager& storage) {
    return academicianLayer.getCourseSchedule(ID, storage);
}

std::string Academician::viewCourseGrades(std::string courseCode,
                                          std::string examType,
                                          DataStorageManager& storage) {
    return academicianLayer.getCourseGrades(ID, courseCode, examType, storage);
}

bool Academician::enterOrUpdateGrade(std::string courseCode,
                                     std::string examType,
                                     std::string studentId,
                                     double score,
                                     DataStorageManager& storage) {
    return academicianLayer.enterOrUpdateGrade(courseCode, examType, studentId, score, storage);
}

bool Academician::assignLetterGrade(std::string studentId,
                                    std::string courseCode,
                                    std::string letterGrade,
                                    DataStorageManager& storage) {
    return academicianLayer.assignLetterGrade(studentId, courseCode, letterGrade, storage);
}

std::string Academician::viewPendingRegistrations(std::string studentId, DataStorageManager& storage) {
    return academicianLayer.getPendingRegistrations(ID, studentId, storage);
}

bool Academician::approveCourseRegistration(std::string studentId,
                                            std::string courseCode,
                                            DataStorageManager& storage) {
    return academicianLayer.approveCourseRegistration(studentId, courseCode, storage);
}

bool Academician::rejectCourseRegistration(std::string studentId,
                                           std::string courseCode,
                                           DataStorageManager& storage) {
    return academicianLayer.rejectCourseRegistration(studentId, courseCode, storage);
}

std::string Academician::viewCourseAttendance(std::string courseCode, DataStorageManager& storage) {
    return academicianLayer.getCourseAttendance(ID, courseCode, storage);
}

bool Academician::recordOrUpdateAttendance(std::string courseCode,
                                           std::string studentId,
                                           int absenceCount,
                                           DataStorageManager& storage) {
    return academicianLayer.recordOrUpdateAttendance(courseCode, studentId, absenceCount, storage);
}

bool Academician::changePassword(std::string oldPassword,
                                 std::string newPassword,
                                 DataStorageManager& storage) {
    return academicianLayer.changePassword(ID, oldPassword, newPassword, storage);
}

void Academician::addTodoTask(std::string task) {
    academicianLayer.addTodoTask(task);
}

bool Academician::removeTodoTask(int index) {
    return academicianLayer.removeTodoTask(index);
}

std::string Academician::viewTodoList() const {
    return academicianLayer.getTodoList();
}
