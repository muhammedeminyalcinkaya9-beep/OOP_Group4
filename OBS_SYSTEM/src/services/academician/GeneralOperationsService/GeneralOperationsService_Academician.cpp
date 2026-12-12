#include "GeneralOperationsService_Academician.h"

GeneralOperationsService_Academician::GeneralOperationsService_Academician() {
}

GeneralOperationsService_Academician::~GeneralOperationsService_Academician() {
}

std::string GeneralOperationsService_Academician::getGeneralInfo(
    std::string academicianId, DataStorageManager& storage) {
    generalInfoService.loadGeneralInfo(academicianId, storage);
    return generalInfoService.getFormattedInfo();
}

std::string GeneralOperationsService_Academician::getAcademicCalendar(
    DataStorageManager& storage) {
    academicCalendarService.loadAcademicCalendar(storage);
    return academicCalendarService.getFormattedCalendar();
}

std::string GeneralOperationsService_Academician::getAdvisees(
    std::string academicianId, DataStorageManager& storage) {
    adviseeAndClassListService.loadAdvisees(academicianId, storage);
    return adviseeAndClassListService.getFormattedAdvisees();
}

std::string GeneralOperationsService_Academician::getClassList(
    std::string courseCode, DataStorageManager& storage) {
    return adviseeAndClassListService.getFormattedClassList(courseCode, storage);
}

std::string GeneralOperationsService_Academician::getExamSchedule(
    std::string academicianId, DataStorageManager& storage) {
    examScheduleService.loadExamSchedule(academicianId, storage);
    return examScheduleService.getFormattedExamSchedule();
}

std::string GeneralOperationsService_Academician::getCourseSchedule(
    std::string academicianId, DataStorageManager& storage) {
    scheduleService.loadSchedule(academicianId, storage);
    return scheduleService.getFormattedSchedule();
}
