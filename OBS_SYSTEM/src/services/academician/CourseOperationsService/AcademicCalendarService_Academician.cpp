#include "AcademicCalendarService_Academician.h"

#include <sstream>

AcademicCalendarService_Academician::AcademicCalendarService_Academician() {
}

AcademicCalendarService_Academician::~AcademicCalendarService_Academician() {
}

void AcademicCalendarService_Academician::loadAcademicCalendar(DataStorageManager& storage) {
    academicCalendarList = storage.getAcademicCalendarList();
}

std::string AcademicCalendarService_Academician::getFormattedCalendar() const {
    std::string result;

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

        if (!result.empty())
            result += "\n\n";
        result += date + " - " + event + " (" + term + ")";
    }

    if (result.empty())
        return "Academic calendar information not found.";
    return result;
}
