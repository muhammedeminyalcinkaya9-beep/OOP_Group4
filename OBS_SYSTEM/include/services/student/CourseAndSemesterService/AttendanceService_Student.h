#ifndef ATTENDANCESERVICE_STUDENT_H
#define ATTENDANCESERVICE_STUDENT_H
#include <string>
#include <vector>

class AttendanceService_Student {
private:
    std::string studentId;                      // Devamsizligi gosterilecek ogrencinin numarasi
    std::vector<std::string> attendanceList;    // attendance.txt'den gelen ham satirlar ([DERS] bloklari + ogrenciNo|sayi)
    std::vector<std::string> enrollmentsList;   // enrollments.txt: ogrencinin hangi dersleri aldigini bulmak icin
    std::vector<std::string> courseCodes;       // Ogrencinin aldigi dersler (ornek: CENG113)
    std::vector<int> absenceCounts;             // courseCodes ile ayni sirada devamsizlik sayilari

    // Akis: enrollments.txt'den ogrencinin dersleri -> attendance.txt'de [DERS] blogunda
    // "ogrenciNo|sayi" satirini bul -> courseCodes / absenceCounts'a yaz.
    // Fonksiyonlar sonra yazilacak.
public:
    AttendanceService_Student();
    ~AttendanceService_Student();
};

#endif // ATTENDANCESERVICE_STUDENT_H
