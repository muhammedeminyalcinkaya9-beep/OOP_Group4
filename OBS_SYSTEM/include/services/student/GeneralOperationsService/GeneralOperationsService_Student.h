#ifndef GENERALOPERATIONSSERVICE_STUDENT_H
#define GENERALOPERATIONSSERVICE_STUDENT_H

#include <string>
#include "DataStorageManager.h"
#include "GeneralInformationService_Student.h"
#include "AcademicCalendarService_Student.h"
#include "AdvisorInformationService_Student.h"
#include "ExamScheduleService_Student.h"
#include "ScheduleService_Student.h"

// Main service (Facade): manages general operation sub-services for the student
class GeneralOperationsService_Student {
private:
    GeneralInformationService_Student generalInfoService;
    AcademicCalendarService_Student academicCalendarService;
    AdvisorInformationService_Student advisorInfoService;
    ExamScheduleService_Student examScheduleService;
    ScheduleService_Student scheduleService;

public:
    GeneralOperationsService_Student();
    ~GeneralOperationsService_Student();

    std::string getGeneralInfo(std::string studentId, DataStorageManager& storage, int simYear = 2026);
    std::string getAcademicCalendar(DataStorageManager& storage);
    std::string getAdvisorInfo(std::string studentId, DataStorageManager& storage);
    std::string getExamSchedule(std::string studentId, DataStorageManager& storage);
    std::string getCourseSchedule(std::string studentId, DataStorageManager& storage);
};

#endif // GENERALOPERATIONSSERVICE_STUDENT_H
