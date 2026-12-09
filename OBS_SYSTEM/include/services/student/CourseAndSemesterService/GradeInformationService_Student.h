#ifndef GRADEINFORMATIONSERVICE_STUDENT_H
#define GRADEINFORMATIONSERVICE_STUDENT_H
#include <string>
#include <vector>

class GradeInformationService_Student {
private:
    std::string studentId;                        // Notlari gosterilecek ogrencinin numarasi
    std::vector<std::string> gradesList;          // grades.txt: [DERS:SINAV] bloklari + ogrenciNo|not
    std::vector<std::string> enrollmentsList;     // enrollments.txt: aktif dersleri (:IP) bulmak icin
    std::vector<std::string> currentCourseCodes;  // "Bu donem" aldigi dersler

    // "Bu donem aldigi" ayrimi: enrollments.txt'de ogrencinin satirinda notu ":IP" olan dersler
    // bu donemin dersleridir (IP = in progress). Digerleri gecmis donemlere aittir.
    // Akis: enrollments.txt -> currentCourseCodes; sonra grades.txt'de bu ders kodlarinin
    // [DERS:midterm/final/lab] bloklarinda ogrenciNo|not satirlarini topla.
    // Veri tipleri ayarlandi, fonksiyonlar sonra yazilacak.
public:
    GradeInformationService_Student();
    ~GradeInformationService_Student();
};

#endif // GRADEINFORMATIONSERVICE_STUDENT_H
