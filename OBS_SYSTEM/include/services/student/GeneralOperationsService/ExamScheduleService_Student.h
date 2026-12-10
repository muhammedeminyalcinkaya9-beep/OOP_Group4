#ifndef EXAMSCHEDULESERVICE_STUDENT_H
#define EXAMSCHEDULESERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Veri kaynaklari: data/enrollments.txt (:IP aktif dersler) + data/exam_schedule.txt (dersKodu|sinavTuru|tarih|saat|derslik)
class ExamScheduleService_Student {
private:
    std::string studentId;
    std::vector<std::string> enrollmentsList;
    std::vector<std::string> examScheduleList;
    std::vector<std::string> activeCourseCodes; // Ogrencinin aktif (:IP) dersleri

    void parseActiveCourses(const std::vector<std::string>& enrollmentsList);

public:
    ExamScheduleService_Student();
    ~ExamScheduleService_Student();

    void loadExamSchedule(std::string id, DataStorageManager& storage); // Aktif derslerin sinav takvimini yukler
    std::string getFormattedExamSchedule() const;                       // Qt ekraninda gostermek icin tek metin dondurur
};

#endif // EXAMSCHEDULESERVICE_STUDENT_H
