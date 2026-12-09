#ifndef SEMESTERGPASERVICE_STUDENT_H
#define SEMESTERGPASERVICE_STUDENT_H
#include <string>
#include <vector>

// SORU (karar sende): Hangi ders hangi donem?
// Su an txt dosyalarinda donem bilgisi YOK:
//  - courses.txt "acilan dersler" listesi, donem sutunu yok.
//  - enrollments.txt ogrenci satiri duz bir ders:not zinciri, donem ayrimi yok (sadece :IP aktif donem demek).
// Donem ortalamasi icin iki secenek var:
//  1) courses.txt'ye donem sutunu ekle (ornek: CENG114|...|5|40|1001|CENG113|2 -> dersin standart donemi 2).
//  2) enrollments.txt'de her donemi ayir (ornek: 23050111039->1:CENG113:BA,MATH104:CB->2:CENG114:AA).
// Hangisini secersek ona gore ayri/ek parse gerekecek. Karar verilince fonksiyonlar yazilacak.
class SemesterGpaService_Student {
private:
    std::string studentId;                       // Ortalamasi hesaplanacak ogrencinin numarasi
    std::vector<std::string> enrollmentsList;    // enrollments.txt
    std::vector<std::string> courseList;         // courses.txt (kredi icin)
    std::vector<std::string> semesterNames;      // Donem adlari (ornek: "1. Donem")
    std::vector<double> semesterGpas;            // semesterNames ile ayni sirada donem ortalamalari

public:
    SemesterGpaService_Student();
    ~SemesterGpaService_Student();
};

#endif // SEMESTERGPASERVICE_STUDENT_H
