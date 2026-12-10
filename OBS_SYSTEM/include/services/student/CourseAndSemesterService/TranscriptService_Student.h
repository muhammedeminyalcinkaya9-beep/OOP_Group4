#ifndef TRANSCRIPTSERVICE_STUDENT_H
#define TRANSCRIPTSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class TranscriptService_Student {
private:
    std::string studentId;                     // Transkripti olusacak ogrencinin numarasi
    std::vector<std::string> enrollmentsList;  // enrollments.txt: ogrenciNo->DERS:HARF->...
    std::vector<std::string> courseList;       // courses.txt: kredi bilgisi icin
    std::vector<std::string> courseCodes;      // Transkriptteki dersler (IP olanlar haric)
    std::vector<std::string> letterGrades;     // courseCodes ile ayni sirada harf notlari (AA, BA, ...)
    std::vector<int> credits;                  // courseCodes ile ayni sirada krediler

    void parseCompletedCourses(const std::vector<std::string>& enrollmentsList); // IP olmayan ders:harf ciftlerini ayiklar
    void matchCourseCredits(const std::vector<std::string>& courseList);         // courses.txt'den ders kredilerini eslestirir
    double letterGradeToPoint(std::string letterGrade) const;                    // Harf notunu 4'luk katsayiya cevirir

public:
    TranscriptService_Student();
    ~TranscriptService_Student();

    void loadTranscript(std::string id, DataStorageManager& storage); // Transkript verilerini yukler
    double calculateAgno() const;                                     // Tamamlanan derslerden genel ortalama (AGNO) hesaplar
    int getTotalCompletedCredits() const;                             // Tamamlanan toplam krediyi dondurur
    std::string getFormattedTranscript() const;                       // Qt ekraninda gostermek icin tek metin dondurur
};

#endif // TRANSCRIPTSERVICE_STUDENT_H
