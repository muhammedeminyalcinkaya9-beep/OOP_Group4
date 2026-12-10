#ifndef ATTENDANCESERVICE_STUDENT_H
#define ATTENDANCESERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class AttendanceService_Student {
private:
    std::string studentId;                      // Devamsizligi gosterilecek ogrencinin numarasi
    std::vector<std::string> attendanceList;    // attendance.txt'den gelen ham satirlar ([DERS] bloklari + ogrenciNo|sayi)
    std::vector<std::string> enrollmentsList;   // enrollments.txt: ogrencinin hangi dersleri aldigini bulmak icin
    std::vector<std::string> courseCodes;       // Ogrencinin aldigi dersler (ornek: CENG113)
    std::vector<int> absenceCounts;             // courseCodes ile ayni sirada devamsizlik sayilari

    void parseEnrolledCourses(const std::vector<std::string>& enrollmentsList); // Ogrencinin ders kodlarini ayiklar
    void parseAttendanceCounts(const std::vector<std::string>& attendanceList); // Her ders icin devamsizlik sayisini bulur

public:
    AttendanceService_Student();
    ~AttendanceService_Student();

    void loadAttendance(std::string id, DataStorageManager& storage); // Storage'dan devamsizlik verilerini yukler
    int getAbsenceForCourse(std::string courseCode) const;            // Tek bir dersin devamsizlik sayisini dondurur
    const std::vector<std::string>& getCourseCodes() const;
    const std::vector<int>& getAbsenceCounts() const;
    std::string getFormattedAttendance() const;                       // Qt ekraninda gostermek icin tek metin dondurur
};

#endif // ATTENDANCESERVICE_STUDENT_H
