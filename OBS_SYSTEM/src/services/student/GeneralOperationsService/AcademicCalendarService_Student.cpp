#include "AcademicCalendarService_Student.h"

#include <sstream>

AcademicCalendarService_Student::AcademicCalendarService_Student() {
}

AcademicCalendarService_Student::~AcademicCalendarService_Student() {
}

void AcademicCalendarService_Student::loadAcademicCalendar(DataStorageManager& storage) {
    academicCalendarList = storage.getAcademicCalendarList();
}

std::string AcademicCalendarService_Student::getFormattedCalendar() const {
    std::string formattedCalendar;

    for (const std::string& line : academicCalendarList) {
        if (line.empty() || line[0] == '#')
            continue;

        std::stringstream stream(line);
        std::string date;
        std::string event;
        std::string term;

        if (!std::getline(stream, date, '|') ||
            !std::getline(stream, event, '|') ||
            !std::getline(stream, term))
            continue;

        if (!formattedCalendar.empty())
            formattedCalendar += "\n\n";

        formattedCalendar += date + " - " + event + " (" + term + ")";
    }

    if (formattedCalendar.empty())
        return "Academic calendar information not found.";

    return formattedCalendar;
}
