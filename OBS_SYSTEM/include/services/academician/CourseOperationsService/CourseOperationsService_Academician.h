#ifndef COURSEOPERATIONSSERVICE_ACADEMICIAN_H
#define COURSEOPERATIONSSERVICE_ACADEMICIAN_H

#include <string>
#include "DataStorageManager.h"
#include "AcademicCalendarService_Academician.h"
#include "CourseScheduleService_Academician.h"
#include "AttendanceService_Academician.h"

// Main service (Facade): manages course operation sub-services for the academician
class CourseOperationsService_Academician {
private:
    AcademicCalendarService_Academician academicCalendarService;
    CourseScheduleService_Academician courseScheduleService;
    AttendanceService_Academician attendanceService;

public:
    CourseOperationsService_Academician();
    ~CourseOperationsService_Academician();

    std::string getAcademicCalendar(DataStorageManager& storage);
    std::string getCourseSchedule(std::string academicianId, DataStorageManager& storage);
    std::string getClassList(std::string courseCode, DataStorageManager& storage);
    std::string getCourseAttendance(std::string academicianId, std::string courseCode, DataStorageManager& storage);
    bool recordOrUpdateAttendance(std::string courseCode,
                                  std::string studentId,
                                  int absenceCount,
                                  DataStorageManager& storage);
};

#endif // COURSEOPERATIONSSERVICE_ACADEMICIAN_H
