#include "CourseAndSemesterService_Academician.h"

CourseAndSemesterService_Academician::CourseAndSemesterService_Academician() {
}

CourseAndSemesterService_Academician::~CourseAndSemesterService_Academician() {
}

std::string CourseAndSemesterService_Academician::getCourseGrades(
    std::string academicianId, std::string courseCode, std::string examType,
    DataStorageManager& storage) {
    gradeService.loadCourseGrades(academicianId, courseCode, examType, storage);
    return gradeService.getFormattedCourseGrades();
}

bool CourseAndSemesterService_Academician::enterOrUpdateGrade(
    std::string courseCode, std::string examType, std::string studentId,
    double score, DataStorageManager& storage) {
    return gradeService.enterOrUpdateGrade(
        courseCode, examType, studentId, score, storage);
}

bool CourseAndSemesterService_Academician::assignLetterGrade(
    std::string studentId, std::string courseCode, std::string letterGrade,
    DataStorageManager& storage) {
    return gradeService.assignLetterGrade(
        studentId, courseCode, letterGrade, storage);
}

std::string CourseAndSemesterService_Academician::getPendingRegistrations(
    std::string academicianId, std::string studentId, DataStorageManager& storage) {
    courseRegistrationApprovalService.loadPendingRegistrations(
        academicianId, studentId, storage);
    return courseRegistrationApprovalService.getFormattedPendingRegistrations();
}

bool CourseAndSemesterService_Academician::approveCourseRegistration(
    std::string studentId, std::string courseCode, DataStorageManager& storage) {
    return courseRegistrationApprovalService.approveCourseRegistration(
        studentId, courseCode, storage);
}

bool CourseAndSemesterService_Academician::rejectCourseRegistration(
    std::string studentId, std::string courseCode, DataStorageManager& storage) {
    return courseRegistrationApprovalService.rejectCourseRegistration(
        studentId, courseCode, storage);
}

double CourseAndSemesterService_Academician::getStudentAgno(
    std::string academicianId, std::string studentId, DataStorageManager& storage) {
    return studentAgnoViewerService.calculateStudentAgno(
        academicianId, studentId, storage);
}

std::string CourseAndSemesterService_Academician::getStudentTranscript(
    std::string academicianId, std::string studentId, DataStorageManager& storage) {
    studentTranscriptViewerService.loadStudentTranscript(
        academicianId, studentId, storage);
    return studentTranscriptViewerService.getFormattedStudentTranscript();
}

std::string CourseAndSemesterService_Academician::getCourseAttendance(
    std::string academicianId, std::string courseCode, DataStorageManager& storage) {
    attendanceService.loadCourseAttendance(academicianId, courseCode, storage);
    return attendanceService.getFormattedCourseAttendance();
}

bool CourseAndSemesterService_Academician::recordOrUpdateAttendance(
    std::string courseCode, std::string studentId, int absenceCount,
    DataStorageManager& storage) {
    return attendanceService.recordOrUpdateAttendance(
        courseCode, studentId, absenceCount, storage);
}
