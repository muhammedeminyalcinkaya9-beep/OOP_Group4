#include "AdvisorOperationsService_Academician.h"

AdvisorOperationsService_Academician::AdvisorOperationsService_Academician() {
}

AdvisorOperationsService_Academician::~AdvisorOperationsService_Academician() {
}

std::string AdvisorOperationsService_Academician::getAdvisees(
    std::string academicianId, DataStorageManager& storage) {
    adviseeListService.loadAdvisees(academicianId, storage);
    return adviseeListService.getFormattedAdvisees();
}

std::string AdvisorOperationsService_Academician::getPendingRegistrations(
    std::string academicianId, std::string studentId, DataStorageManager& storage) {
    courseRegistrationApprovalService.loadPendingRegistrations(
        academicianId, studentId, storage);
    return courseRegistrationApprovalService.getFormattedPendingRegistrations();
}

bool AdvisorOperationsService_Academician::approveCourseRegistration(
    std::string studentId, std::string courseCode, DataStorageManager& storage) {
    return courseRegistrationApprovalService.approveCourseRegistration(
        studentId, courseCode, storage);
}

bool AdvisorOperationsService_Academician::rejectCourseRegistration(
    std::string studentId, std::string courseCode, DataStorageManager& storage) {
    return courseRegistrationApprovalService.rejectCourseRegistration(
        studentId, courseCode, storage);
}
