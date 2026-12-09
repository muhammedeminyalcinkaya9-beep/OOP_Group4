#ifndef TRANSCRIPTSERVICE_STUDENT_H
#define TRANSCRIPTSERVICE_STUDENT_H
#include <string>
#include <vector>

class TranscriptService_Student {
private:
    std::string studentId;                     // Transkripti olusacak ogrencinin numarasi
    std::vector<std::string> enrollmentsList;  // enrollments.txt: ogrenciNo->DERS:HARF->...
    std::vector<std::string> courseList;       // courses.txt: kredi bilgisi icin
    std::vector<std::string> courseCodes;      // Transkriptteki dersler (IP olanlar haric)
    std::vector<std::string> letterGrades;     // courseCodes ile ayni sirada harf notlari (AA, BA, ...)
    std::vector<int> credits;                  // courseCodes ile ayni sirada krediler

    // Akis: enrollments.txt satirini ogrenciNo ile bul -> "DERS:HARF" ciftlerini courseCodes/letterGrades'e ayir
    // (IP olanlari atla) -> kredileri courses.txt'den credits'e doldur.
    // Fonksiyonlar sonra yazilacak.
public:
    TranscriptService_Student();
    ~TranscriptService_Student();
};

#endif // TRANSCRIPTSERVICE_STUDENT_H
