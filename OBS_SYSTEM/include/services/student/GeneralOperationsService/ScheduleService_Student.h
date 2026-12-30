#ifndef SCHEDULESERVICE_STUDENT_H
#define SCHEDULESERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Data sources: data/enrollments.txt (:IP active courses) + data/schedule.txt (courseCode|day|time|room)
class ScheduleService_Student {
private:
    std::string studentId;
    std::vector<std::string> enrollmentsList;
    std::vector<std::string> scheduleList;
    std::vector<std::string> activeCourseCodes; // Student's active (:IP) courses

    void parseActiveCourses(const std::vector<std::string>& enrollmentsList);

public:
    ScheduleService_Student();
    ~ScheduleService_Student();

    void loadSchedule(std::string id, DataStorageManager& storage); // Loads weekly schedule for active courses
    std::string getFormattedSchedule() const;                       // Returns formatted string for Qt UI display
};

#endif // SCHEDULESERVICE_STUDENT_H
