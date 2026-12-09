#ifndef ATTENDANCESERVICE_ACADEMICIAN_H
#define ATTENDANCESERVICE_ACADEMICIAN_H

#include <string>
#include <vector>

// Akademisyen kendi verdigi derslerde ogrencilerin devamsizlik sayisini girer/gunceller.
// Veri kaynaklari: courses.txt (hocanin dersleri) + attendance.txt ([DERS] bloklari)
class AttendanceService_Academician {
private:
    std::string academicianId;                  // Giris yapan akademisyenin ID'si
    std::string selectedCourseCode;             // Devamsizlik girilecek ders kodu
    std::vector<std::string> attendanceList;    // attendance.txt satirlari
    std::vector<std::string> studentIds;        // Dersi alan ogrenci numaralari
    std::vector<int> absenceCounts;             // studentIds ile ayni sirada devamsizlik sayilari

public:
    AttendanceService_Academician();
    ~AttendanceService_Academician();
};

#endif // ATTENDANCESERVICE_ACADEMICIAN_H
