#include "CourseOperationsService_Academician.h"

CourseOperationsService_Academician::CourseOperationsService_Academician() {
}

CourseOperationsService_Academician::~CourseOperationsService_Academician() {
}

std::string CourseOperationsService_Academician::getAcademicCalendar(
    DataStorageManager& storage) {
    academicCalendarService.loadAcademicCalendar(storage);
    return academicCalendarService.getFormattedCalendar();
}

std::string CourseOperationsService_Academician::getCourseSchedule(
    std::string academicianId, DataStorageManager& storage) {
    courseScheduleService.loadSchedule(academicianId, storage);
    return courseScheduleService.getFormattedSchedule();
}

std::string CourseOperationsService_Academician::getClassList(
    std::string courseCode, DataStorageManager& storage) {
    return courseScheduleService.getFormattedClassList(courseCode, storage);
}

std::string CourseOperationsService_Academician::getCourseAttendance(
    std::string academicianId, std::string courseCode, DataStorageManager& storage) {
    attendanceService.loadCourseAttendance(academicianId, courseCode, storage);
    return attendanceService.getFormattedCourseAttendance();
}

bool CourseOperationsService_Academician::recordOrUpdateAttendance(
    std::string courseCode, std::string studentId, int absenceCount,
    DataStorageManager& storage) {
    return attendanceService.recordOrUpdateAttendance(
        courseCode, studentId, absenceCount, storage);
}
