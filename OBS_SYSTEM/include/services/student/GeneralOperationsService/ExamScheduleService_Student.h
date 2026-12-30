#ifndef EXAMSCHEDULESERVICE_STUDENT_H
#define EXAMSCHEDULESERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Data sources: data/enrollments.txt (:IP active courses) + data/exam_schedule.txt (courseCode|examType|date|time|room)
class ExamScheduleService_Student {
private:
    std::string studentId;
    std::vector<std::string> enrollmentsList;
    std::vector<std::string> examScheduleList;
    std::vector<std::string> activeCourseCodes; // Student's active (:IP) courses

    void parseActiveCourses(const std::vector<std::string>& enrollmentsList);

public:
    ExamScheduleService_Student();
    ~ExamScheduleService_Student();

    void loadExamSchedule(std::string id, DataStorageManager& storage); // Loads exam schedule for active courses
    std::string getFormattedExamSchedule() const;                       // Returns formatted string for Qt UI display
};

#endif // EXAMSCHEDULESERVICE_STUDENT_H
