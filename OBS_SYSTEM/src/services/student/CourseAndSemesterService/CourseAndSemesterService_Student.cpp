#include "CourseAndSemesterService_Student.h"

CourseAndSemesterService_Student::CourseAndSemesterService_Student() {
}

CourseAndSemesterService_Student::~CourseAndSemesterService_Student() {
}

std::string CourseAndSemesterService_Student::getGrades(
    std::string studentId, DataStorageManager& storage) {
    gradeInfoService.loadGrades(studentId, storage);
    return gradeInfoService.getFormattedGrades();
}

std::string CourseAndSemesterService_Student::getGradesByCourse(
    std::string studentId, std::string courseCode, DataStorageManager& storage) {
    gradeInfoService.loadGrades(studentId, storage);
    return gradeInfoService.getFormattedGradesByCourse(courseCode);
}

std::vector<std::string> CourseAndSemesterService_Student::getActiveCourseCodes(
    std::string studentId, DataStorageManager& storage) {
    gradeInfoService.loadGrades(studentId, storage);
    return gradeInfoService.getCurrentCourseCodes();
}

std::string CourseAndSemesterService_Student::getAvailableCourses(
    std::string studentId, DataStorageManager& storage) {
    courseRegistrationService.loadAvailableCourses(studentId, storage);
    return courseRegistrationService.getFormattedAvailableCourses();
}

std::string CourseAndSemesterService_Student::getPendingCourses(
    std::string studentId, DataStorageManager& storage) {
    courseRegistrationService.loadPendingCourses(studentId, storage);
    return courseRegistrationService.getFormattedPendingCourses();
}

bool CourseAndSemesterService_Student::addCourseToSelection(std::string courseCode) {
    return courseRegistrationService.addCourseToSelection(courseCode);
}

bool CourseAndSemesterService_Student::removeCourseFromSelection(std::string courseCode) {
    return courseRegistrationService.removeCourseFromSelection(courseCode);
}

bool CourseAndSemesterService_Student::submitCourseRegistration(DataStorageManager& storage) {
    return courseRegistrationService.submitRegistration(storage);
}

std::string CourseAndSemesterService_Student::getSemesterGpas(
    std::string studentId, DataStorageManager& storage) {
    semesterGpaService.loadSemesterGpas(studentId, storage);
    return semesterGpaService.getFormattedSemesterGpas();
}

std::string CourseAndSemesterService_Student::getTranscript(
    std::string studentId, DataStorageManager& storage) {
    transcriptService.loadTranscript(studentId, storage);
    return transcriptService.getFormattedTranscript();
}

double CourseAndSemesterService_Student::getAgno(
    std::string studentId, DataStorageManager& storage) {
    transcriptService.loadTranscript(studentId, storage);
    return transcriptService.calculateAgno();
}

std::string CourseAndSemesterService_Student::getAttendance(
    std::string studentId, DataStorageManager& storage) {
    attendanceService.loadAttendance(studentId, storage);
    return attendanceService.getFormattedAttendance();
}
