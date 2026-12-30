#ifndef EXAMSCHEDULESERVICE_ACADEMICIAN_H
#define EXAMSCHEDULESERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Data sources: courses.txt (instructor's courses) + exam_schedule.txt
class ExamScheduleService_Academician {
private:
    std::string academicianId;
    std::vector<std::string> courseList;
    std::vector<std::string> examScheduleList;
    std::vector<std::string> givenCourseCodes;

    void parseGivenCourses(const std::vector<std::string>& courseList);

public:
    ExamScheduleService_Academician();
    ~ExamScheduleService_Academician();

    void loadExamSchedule(std::string id, DataStorageManager& storage);
    std::string getFormattedExamSchedule() const;
};

#endif // EXAMSCHEDULESERVICE_ACADEMICIAN_H
