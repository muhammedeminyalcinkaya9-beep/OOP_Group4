#ifndef ACADEMICIANLAYER_H
#define ACADEMICIANLAYER_H

#include "GeneralOperationsService_Academician.h"
#include "CourseAndSemesterService_Academician.h"
#include "UserService_Academician.h"

class AcademicianLayer {
private:
    GeneralOperationsService_Academician generalOpsService;
    CourseAndSemesterService_Academician courseAndSemesterService;
    UserService_Academician userService;

public:
    AcademicianLayer();
    ~AcademicianLayer();
};

#endif // ACADEMICIANLAYER_H
