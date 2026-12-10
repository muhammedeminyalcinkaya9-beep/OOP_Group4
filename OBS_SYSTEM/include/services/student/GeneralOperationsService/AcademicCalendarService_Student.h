#ifndef ACADEMICCALENDARSERVICE_STUDENT_H
#define ACADEMICCALENDARSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Veri kaynagi: data/academic_calendar.txt (tarih|etkinlik|donem)
class AcademicCalendarService_Student {
private:
    std::vector<std::string> academicCalendarList; // academic_calendar.txt'den gelen ham satirlar

public:
    AcademicCalendarService_Student();
    ~AcademicCalendarService_Student();

    void loadAcademicCalendar(DataStorageManager& storage); // Storage'dan akademik takvimi yukler
    std::string getFormattedCalendar() const;               // Qt ekraninda gostermek icin tek metin dondurur
};

#endif // ACADEMICCALENDARSERVICE_STUDENT_H
