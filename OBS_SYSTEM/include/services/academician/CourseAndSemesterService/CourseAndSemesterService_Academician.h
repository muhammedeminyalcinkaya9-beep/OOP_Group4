#ifndef COURSEANDSEMESTERSERVICE_ACADEMICIAN_H
#define COURSEANDSEMESTERSERVICE_ACADEMICIAN_H

#include "GradeService_Academician.h"
#include "CourseRegistrationService_Academician.h"
#include "AgnoService_Academician.h"
#include "TranscriptService_Academician.h"
#include "AttendanceService_Academician.h"

// Ana servis (Facade): akademisyenin ders ve donem alt servislerini dogrudan nesne olarak tutar
class CourseAndSemesterService_Academician {
private:
    GradeService_Academician gradeService;
    CourseRegistrationService_Academician courseRegistrationService;
    AgnoService_Academician agnoService;
    TranscriptService_Academician transcriptService;
    AttendanceService_Academician attendanceService;

public:
    CourseAndSemesterService_Academician();
    ~CourseAndSemesterService_Academician();
};

#endif // COURSEANDSEMESTERSERVICE_ACADEMICIAN_H
