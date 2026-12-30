#ifndef ACADEMICCALENDARSERVICE_STUDENT_H
#define ACADEMICCALENDARSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Data source: data/academic_calendar.txt (date|event|term)
class AcademicCalendarService_Student {
private:
    std::vector<std::string> academicCalendarList; // Raw lines from academic_calendar.txt

public:
    AcademicCalendarService_Student();
    ~AcademicCalendarService_Student();

    void loadAcademicCalendar(DataStorageManager& storage); // Loads academic calendar from storage
    std::string getFormattedCalendar() const;               // Returns formatted string for Qt UI display
};

#endif // ACADEMICCALENDARSERVICE_STUDENT_H
