#ifndef GRADEINFORMATIONSERVICE_STUDENT_H
#define GRADEINFORMATIONSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class GradeInformationService_Student {
private:
    std::string studentId;                        // Notlari gosterilecek ogrencinin numarasi
    std::vector<std::string> gradesList;          // grades.txt: [DERS:SINAV] bloklari + ogrenciNo|not
    std::vector<std::string> enrollmentsList;     // enrollments.txt: aktif dersleri (:IP) bulmak icin
    std::vector<std::string> currentCourseCodes;  // "Bu donem" aldigi dersler

    void parseCurrentCourses(const std::vector<std::string>& enrollmentsList); // ":IP" olan aktif donem derslerini ayiklar

public:
    GradeInformationService_Student();
    ~GradeInformationService_Student();

    void loadGrades(std::string id, DataStorageManager& storage);          // Storage'dan aktif dersleri ve sinav notlarini yukler
    std::string getFormattedGrades() const;                                // Tum aktif derslerin notlarini tek metin dondurur
    std::string getFormattedGradesByCourse(std::string courseCode) const;  // Tek bir dersin (midterm/final/lab) notlarini dondurur
    const std::vector<std::string>& getCurrentCourseCodes() const;
};

#endif // GRADEINFORMATIONSERVICE_STUDENT_H
