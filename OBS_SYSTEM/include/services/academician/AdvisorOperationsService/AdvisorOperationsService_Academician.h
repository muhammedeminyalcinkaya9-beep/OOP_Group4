#ifndef ADVISOROPERATIONSSERVICE_ACADEMICIAN_H
#define ADVISOROPERATIONSSERVICE_ACADEMICIAN_H

#include <string>
#include "DataStorageManager.h"
#include "AdviseeListService_Academician.h"
#include "CourseRegistrationApprovalService_Academician.h"

// Ana servis (Facade): akademisyenin danismanlik alt servislerini yonetir
class AdvisorOperationsService_Academician {
private:
    AdviseeListService_Academician adviseeListService;
    CourseRegistrationApprovalService_Academician courseRegistrationApprovalService;

public:
    AdvisorOperationsService_Academician();
    ~AdvisorOperationsService_Academician();

    std::string getAdvisees(std::string academicianId, DataStorageManager& storage);
    std::string getPendingRegistrations(std::string academicianId,
                                        std::string studentId,
                                        DataStorageManager& storage);
    bool approveCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);
    bool rejectCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);
};

#endif // ADVISOROPERATIONSSERVICE_ACADEMICIAN_H
