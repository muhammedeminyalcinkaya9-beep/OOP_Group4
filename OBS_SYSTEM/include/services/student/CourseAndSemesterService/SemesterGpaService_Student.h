#ifndef SEMESTERGPASERVICE_STUDENT_H
#define SEMESTERGPASERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// DNO calculation uses the optional seventh field in courses.txt:
// dersKodu|dersAdi|kredi|kontenjan|akademisyenid|onKosul|yariyil
// The student's first two ID digits determine the entry year (22 -> 2022).
// Curriculum semester 1 is the entry year's Fall term; semester 2 is Spring.
// IP and PENDING grades are excluded from the semester average.
class SemesterGpaService_Student {
private:
    std::string studentId;                       // Ortalamasi hesaplanacak ogrencinin numarasi
    std::vector<std::string> enrollmentsList;    // enrollments.txt
    std::vector<std::string> courseList;         // courses.txt (kredi ve yariyil icin)
    std::vector<std::string> semesterNames;      // Akademik donem adlari (ornek: "2022-2023 Güz")
    std::vector<double> semesterGpas;            // semesterNames ile ayni sirada donem ortalamalari

    double letterGradeToPoint(std::string letterGrade) const; // Harf notunu 4'luk katsayiya cevirir
    void calculateAllSemesters();                             // Donem bazli ortalamalari hesaplayip vektorlere doldurur

public:
    SemesterGpaService_Student();
    ~SemesterGpaService_Student();

    void loadSemesterGpas(std::string id, DataStorageManager& storage); // Verileri cekip donem ortalamalarini yukler
    double getSemesterGpa(int semesterIndex) const;                     // Belirli bir donemin ortalamasini dondurur
    std::string getFormattedSemesterGpas() const;                       // Qt ekraninda gostermek icin tek metin dondurur
};

#endif // SEMESTERGPASERVICE_STUDENT_H
