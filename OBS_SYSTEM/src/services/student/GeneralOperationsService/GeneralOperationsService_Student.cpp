#include "GeneralOperationsService_Student.h"

GeneralOperationsService_Student::GeneralOperationsService_Student() {
}

GeneralOperationsService_Student::~GeneralOperationsService_Student() {
}

std::string GeneralOperationsService_Student::getGeneralInfo(
    std::string studentId, DataStorageManager& storage, int simYear) {
    generalInfoService.loadGeneralInfo(studentId, storage, simYear);
    return generalInfoService.getFormattedInfo();
}

std::string GeneralOperationsService_Student::getAcademicCalendar(
    DataStorageManager& storage) {
    academicCalendarService.loadAcademicCalendar(storage);
    return academicCalendarService.getFormattedCalendar();
}

std::string GeneralOperationsService_Student::getAdvisorInfo(
    std::string studentId, DataStorageManager& storage) {
    advisorInfoService.loadAdvisorInfo(studentId, storage);
    return advisorInfoService.getFormattedInfo();
}

std::string GeneralOperationsService_Student::getExamSchedule(
    std::string studentId, DataStorageManager& storage) {
    examScheduleService.loadExamSchedule(studentId, storage);
    return examScheduleService.getFormattedExamSchedule();
}

std::string GeneralOperationsService_Student::getCourseSchedule(
    std::string studentId, DataStorageManager& storage) {
    scheduleService.loadSchedule(studentId, storage);
    return scheduleService.getFormattedSchedule();
}
