#ifndef GENERALOPERATIONSSERVICE_ACADEMICIAN_H
#define GENERALOPERATIONSSERVICE_ACADEMICIAN_H

#include "GeneralInformationService_Academician.h"
#include "AcademicCalendarService_Academician.h"
#include "AdvisorInformationService_Academician.h"
#include "ExamScheduleService_Academician.h"
#include "ScheduleService_Academician.h"

class GeneralOperationsService_Academician {
private:
    GeneralInformationService_Academician generalInfoService;
    AcademicCalendarService_Academician academicCalendarService;
    AdvisorInformationService_Academician advisorInfoService;
    ExamScheduleService_Academician examScheduleService;
    ScheduleService_Academician scheduleService;

public:
    GeneralOperationsService_Academician();
    ~GeneralOperationsService_Academician();
};

#endif // GENERALOPERATIONSSERVICE_ACADEMICIAN_H
