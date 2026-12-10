#ifndef GENERALOPERATIONSSERVICE_ACADEMICIAN_H
#define GENERALOPERATIONSSERVICE_ACADEMICIAN_H

#include <string>
#include "DataStorageManager.h"
#include "GeneralInformationService_Academician.h"
#include "AcademicCalendarService_Academician.h"
#include "AdviseeAndClassListService_Academician.h"
#include "ExamScheduleService_Academician.h"
#include "ScheduleService_Academician.h"

// Ana servis (Facade): akademisyenin genel islem alt servislerini yonetir
class GeneralOperationsService_Academician {
private:
    GeneralInformationService_Academician generalInfoService;
    AcademicCalendarService_Academician academicCalendarService;
    AdviseeAndClassListService_Academician adviseeAndClassListService;
    ExamScheduleService_Academician examScheduleService;
    ScheduleService_Academician scheduleService;

public:
    GeneralOperationsService_Academician();
    ~GeneralOperationsService_Academician();

    std::string getGeneralInfo(std::string academicianId, DataStorageManager& storage);
    std::string getAcademicCalendar(DataStorageManager& storage);
    std::string getAdvisees(std::string academicianId, DataStorageManager& storage);
    std::string getClassList(std::string courseCode, DataStorageManager& storage);
    std::string getExamSchedule(std::string academicianId, DataStorageManager& storage);
    std::string getCourseSchedule(std::string academicianId, DataStorageManager& storage);
};

#endif // GENERALOPERATIONSSERVICE_ACADEMICIAN_H
