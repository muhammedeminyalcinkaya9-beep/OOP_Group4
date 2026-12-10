#ifndef ATTENDANCESERVICE_ACADEMICIAN_H
#define ATTENDANCESERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Akademisyen kendi verdigi derslerde ogrencilerin devamsizlik sayisini girer/gunceller.
// Veri kaynaklari: courses.txt (hocanin dersleri) + attendance.txt ([DERS] bloklari)
class AttendanceService_Academician {
private:
    std::string academicianId;                  // Giris yapan akademisyenin ID'si
    std::string selectedCourseCode;             // Devamsizlik girilecek ders kodu
    std::vector<std::string> attendanceList;    // attendance.txt satirlari
    std::vector<std::string> studentIds;        // Dersi alan ogrenci numaralari
    std::vector<int> absenceCounts;             // studentIds ile ayni sirada devamsizlik sayilari

    bool isInstructorOfCourse(std::string courseCode, const std::vector<std::string>& courseList) const;
    void parseCourseAttendance(const std::vector<std::string>& attendanceList);

public:
    AttendanceService_Academician();
    ~AttendanceService_Academician();

    void loadCourseAttendance(std::string academicianId, std::string courseCode, DataStorageManager& storage);
    bool recordOrUpdateAttendance(std::string courseCode,
                                  std::string studentId,
                                  int absenceCount,
                                  DataStorageManager& storage);
    const std::vector<std::string>& getStudentIds() const;
    const std::vector<int>& getAbsenceCounts() const;
    std::string getFormattedCourseAttendance() const;
};

#endif // ATTENDANCESERVICE_ACADEMICIAN_H
