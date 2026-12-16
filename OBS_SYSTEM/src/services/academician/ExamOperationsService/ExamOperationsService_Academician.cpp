#include "ExamOperationsService_Academician.h"

ExamOperationsService_Academician::ExamOperationsService_Academician() {
}

ExamOperationsService_Academician::~ExamOperationsService_Academician() {
}

std::string ExamOperationsService_Academician::getExamSchedule(
    std::string academicianId, DataStorageManager& storage) {
    examScheduleService.loadExamSchedule(academicianId, storage);
    return examScheduleService.getFormattedExamSchedule();
}

std::string ExamOperationsService_Academician::getCourseGrades(
    std::string academicianId, std::string courseCode, std::string examType,
    DataStorageManager& storage) {
    gradeEnteringService.loadCourseGrades(academicianId, courseCode, examType, storage);
    return gradeEnteringService.getFormattedCourseGrades();
}

bool ExamOperationsService_Academician::enterOrUpdateGrade(
    std::string courseCode, std::string examType, std::string studentId,
    double score, DataStorageManager& storage) {
    return gradeEnteringService.enterOrUpdateGrade(
        courseCode, examType, studentId, score, storage);
}

bool ExamOperationsService_Academician::assignLetterGrade(
    std::string studentId, std::string courseCode, std::string letterGrade,
    DataStorageManager& storage) {
    return gradeEnteringService.assignLetterGrade(
        studentId, courseCode, letterGrade, storage);
}
