#ifndef COURSEREGISTRATIONAPPROVALSERVICE_ACADEMICIAN_H
#define COURSEREGISTRATIONAPPROVALSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Danisman akademisyen, kendi ogrencilerinin sectigi ders kayitlarini goruntuler ve onaylar/reddeder.
// Veri kaynaklari: users.txt (danismanin ogrencileri) + enrollments.txt + courses.txt (kontenjan)
class CourseRegistrationApprovalService_Academician {
private:
    std::string academicianId;                  // Danisman akademisyenin ID'si
    std::string targetStudentId;                // Kaydi incelenen ogrencinin numarasi
    std::vector<std::string> usersList;         // users.txt: bu hocanin danismani oldugu ogrenciler
    std::vector<std::string> enrollmentsList;   // enrollments.txt: ogrencinin ders kayitlari
    std::vector<std::string> pendingCourses;    // Onay bekleyen ders kodlari

    bool isAdvisorOfStudent(std::string studentId) const;
    void parsePendingCourses();

public:
    CourseRegistrationApprovalService_Academician();
    ~CourseRegistrationApprovalService_Academician();

    void loadPendingRegistrations(std::string academicianId, std::string studentId, DataStorageManager& storage);
    bool approveCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);
    bool rejectCourseRegistration(std::string studentId, std::string courseCode, DataStorageManager& storage);
    const std::vector<std::string>& getPendingCourses() const;
    std::string getFormattedPendingRegistrations() const;
};

#endif // COURSEREGISTRATIONAPPROVALSERVICE_ACADEMICIAN_H
