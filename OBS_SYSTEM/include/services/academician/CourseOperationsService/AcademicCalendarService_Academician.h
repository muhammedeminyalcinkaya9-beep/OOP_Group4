#ifndef ACADEMICCALENDARSERVICE_ACADEMICIAN_H
#define ACADEMICCALENDARSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class AcademicCalendarService_Academician {
private:
    std::vector<std::string> academicCalendarList;

public:
    AcademicCalendarService_Academician();
    ~AcademicCalendarService_Academician();

    void loadAcademicCalendar(DataStorageManager& storage);
    std::string getFormattedCalendar() const;
};

#endif // ACADEMICCALENDARSERVICE_ACADEMICIAN_H
