#ifndef GRADESERVICE_ACADEMICIAN_H
#define GRADESERVICE_ACADEMICIAN_H

#include <string>
#include <vector>

// Akademisyen verdigi derslerin sinav notlarini (midterm, final, lab) girer/gunceller.
// Veri kaynaklari: courses.txt (hocanin verdigi dersler) + grades.txt ([DERS:SINAV] bloklari)
class GradeService_Academician {
private:
    std::string academicianId;             // Giris yapan akademisyenin ID'si
    std::string selectedCourseCode;        // Not girilecek ders kodu (ornek: CENG113)
    std::string selectedExamType;          // Sinav turu (midterm, final, lab)
    std::vector<std::string> courseList;   // courses.txt satirlari (hocanin derslerini bulmak icin)
    std::vector<std::string> gradesList;   // grades.txt satirlari
    std::vector<std::string> studentIds;   // Dersi alan ogrenci numaralari
    std::vector<double> scores;            // studentIds ile ayni sirada ogrenci notlari

public:
    GradeService_Academician();
    ~GradeService_Academician();
};

#endif // GRADESERVICE_ACADEMICIAN_H
