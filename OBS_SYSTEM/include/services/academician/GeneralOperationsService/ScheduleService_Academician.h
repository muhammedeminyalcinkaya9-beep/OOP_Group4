#ifndef SCHEDULESERVICE_ACADEMICIAN_H
#define SCHEDULESERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Veri kaynaklari: courses.txt (hocanin dersleri) + schedule.txt
class ScheduleService_Academician {
private:
    std::string academicianId;
    std::vector<std::string> courseList;
    std::vector<std::string> scheduleList;
    std::vector<std::string> givenCourseCodes;

    void parseGivenCourses(const std::vector<std::string>& courseList);

public:
    ScheduleService_Academician();
    ~ScheduleService_Academician();

    void loadSchedule(std::string id, DataStorageManager& storage);
    std::string getFormattedSchedule() const;
};

#endif // SCHEDULESERVICE_ACADEMICIAN_H
