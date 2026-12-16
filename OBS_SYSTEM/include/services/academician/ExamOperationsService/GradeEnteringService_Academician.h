#ifndef GRADEENTERINGSERVICE_ACADEMICIAN_H
#define GRADEENTERINGSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Akademisyen verdigi derslerin sinav notlarini (midterm, final, lab) girer/gunceller.
// Veri kaynaklari: courses.txt (hocanin verdigi dersler) + grades.txt ([DERS:SINAV] bloklari)
class GradeEnteringService_Academician {
private:
    std::string academicianId;             // Giris yapan akademisyenin ID'si
    std::string selectedCourseCode;        // Not girilecek ders kodu (ornek: CENG113)
    std::string selectedExamType;          // Sinav turu (midterm, final, lab)
    std::vector<std::string> courseList;   // courses.txt satirlari (hocanin derslerini bulmak icin)
    std::vector<std::string> gradesList;   // grades.txt satirlari
    std::vector<std::string> studentIds;   // Dersi alan ogrenci numaralari
    std::vector<double> scores;            // studentIds ile ayni sirada ogrenci notlari

    bool isInstructorOfCourse(std::string courseCode) const;
    void parseCourseGrades();

public:
    GradeEnteringService_Academician();
    ~GradeEnteringService_Academician();

    void loadCourseGrades(std::string academicianId,
                          std::string courseCode,
                          std::string examType,
                          DataStorageManager& storage);
    bool enterOrUpdateGrade(std::string courseCode,
                            std::string examType,
                            std::string studentId,
                            double score,
                            DataStorageManager& storage);
    bool assignLetterGrade(std::string studentId,
                           std::string courseCode,
                           std::string letterGrade,
                           DataStorageManager& storage);
    const std::vector<std::string>& getStudentIds() const;
    const std::vector<double>& getScores() const;
    std::string getFormattedCourseGrades() const;
};

#endif // GRADEENTERINGSERVICE_ACADEMICIAN_H
