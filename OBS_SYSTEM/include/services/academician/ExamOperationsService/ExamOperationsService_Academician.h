#ifndef EXAMOPERATIONSSERVICE_ACADEMICIAN_H
#define EXAMOPERATIONSSERVICE_ACADEMICIAN_H

#include <string>
#include "DataStorageManager.h"
#include "ExamScheduleService_Academician.h"
#include "GradeEnteringService_Academician.h"

// Main service (Facade): manages exam schedule and grade entry sub-services for the academician
class ExamOperationsService_Academician {
private:
    ExamScheduleService_Academician examScheduleService;
    GradeEnteringService_Academician gradeEnteringService;

public:
    ExamOperationsService_Academician();
    ~ExamOperationsService_Academician();

    std::string getExamSchedule(std::string academicianId, DataStorageManager& storage);
    std::string getCourseGrades(std::string academicianId,
                                std::string courseCode,
                                std::string examType,
                                DataStorageManager& storage);
    bool enterOrUpdateGrade(std::string courseCode,
                            std::string examType,
                            std::string studentId,
                            double score,
                            DataStorageManager& storage);
    bool assignLetterGrade(std::string studentId,
                           std::string courseCode,
                           std::string letterGrade,
                           DataStorageManager& storage);
};

#endif // EXAMOPERATIONSSERVICE_ACADEMICIAN_H
