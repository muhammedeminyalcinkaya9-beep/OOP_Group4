#ifndef COURSESCHEDULESERVICE_ACADEMICIAN_H
#define COURSESCHEDULESERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Data sources: courses.txt (instructor's courses) + schedule.txt + enrollments.txt
class CourseScheduleService_Academician {
private:
    std::string academicianId;
    std::vector<std::string> courseList;
    std::vector<std::string> scheduleList;
    std::vector<std::string> givenCourseCodes;

    void parseGivenCourses(const std::vector<std::string>& courseList);

public:
    CourseScheduleService_Academician();
    ~CourseScheduleService_Academician();

    void loadSchedule(std::string id, DataStorageManager& storage);
    std::string getFormattedSchedule() const;
    std::string getFormattedClassList(std::string courseCode, DataStorageManager& storage) const;
};

#endif // COURSESCHEDULESERVICE_ACADEMICIAN_H
