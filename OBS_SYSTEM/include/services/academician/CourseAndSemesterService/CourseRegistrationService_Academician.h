#ifndef COURSEREGISTRATIONSERVICE_ACADEMICIAN_H
#define COURSEREGISTRATIONSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>

// Danisman akademisyen, kendi ogrencilerinin sectigi ders kayitlarini goruntuler ve onaylar.
// Veri kaynaklari: users.txt (danismanin ogrencileri) + enrollments.txt + courses.txt (kontenjan)
class CourseRegistrationService_Academician {
private:
    std::string academicianId;                  // Danisman akademisyenin ID'si
    std::string targetStudentId;                // Kaydi incelenen ogrencinin numarasi
    std::vector<std::string> usersList;         // users.txt: bu hocanin danismani oldugu ogrenciler
    std::vector<std::string> enrollmentsList;   // enrollments.txt: ogrencinin ders kayitlari
    std::vector<std::string> pendingCourses;    // Onay bekleyen ders kodlari

public:
    CourseRegistrationService_Academician();
    ~CourseRegistrationService_Academician();
};

#endif // COURSEREGISTRATIONSERVICE_ACADEMICIAN_H
