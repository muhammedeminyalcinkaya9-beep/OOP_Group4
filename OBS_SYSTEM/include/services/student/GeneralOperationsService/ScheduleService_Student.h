#ifndef SCHEDULESERVICE_STUDENT_H
#define SCHEDULESERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Veri kaynaklari: data/enrollments.txt (:IP aktif dersler) + data/schedule.txt (dersKodu|gun|saat|derslik)
class ScheduleService_Student {
private:
    std::string studentId;
    std::vector<std::string> enrollmentsList;
    std::vector<std::string> scheduleList;
    std::vector<std::string> activeCourseCodes; // Ogrencinin aktif (:IP) dersleri

    void parseActiveCourses(const std::vector<std::string>& enrollmentsList);

public:
    ScheduleService_Student();
    ~ScheduleService_Student();

    void loadSchedule(std::string id, DataStorageManager& storage); // Aktif derslerin haftalik programini yukler
    std::string getFormattedSchedule() const;                       // Qt ekraninda gostermek icin tek metin dondurur
};

#endif // SCHEDULESERVICE_STUDENT_H
