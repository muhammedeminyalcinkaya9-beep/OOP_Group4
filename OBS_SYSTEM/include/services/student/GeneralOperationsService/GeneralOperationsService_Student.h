#ifndef GENERALOPERATIONSSERVICE_STUDENT_H
#define GENERALOPERATIONSSERVICE_STUDENT_H

#include "GeneralInformationService_Student.h"
#include "AcademicCalendarService_Student.h"
#include "AdvisorInformationService_Student.h"
#include "ExamScheduleService_Student.h"
#include "ScheduleService_Student.h"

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
};

#endif // GENERALOPERATIONSSERVICE_STUDENT_H
