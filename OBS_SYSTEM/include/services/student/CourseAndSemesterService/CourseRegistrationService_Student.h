#ifndef COURSEREGISTRATIONSERVICE_STUDENT_H
#define COURSEREGISTRATIONSERVICE_STUDENT_H
#include <string>
#include <vector>

class CourseRegistrationService_Student {
private:
    std::string studentId;                       // Ders sececek ogrencinin numarasi
    std::vector<std::string> courseList;         // courses.txt: dersKodu|dersAdi|kredi|kontenjan|akademisyenId|onKosul
    std::vector<std::string> enrollmentsList;    // enrollments.txt: ogrencinin gecmis/aktif dersleri ve notlari
    std::vector<std::string> availableCourses;   // Ogrencinin alabilecegi dersler (on kosulu saglanmis, daha once gecmemis)
    std::vector<std::string> selectedCourses;    // Ogrencinin bu donem sectigi dersler (kayit onaya gidecek)

    // Akis: courses.txt'deki her dersin onKosul alanini kontrol et. On kosul dersi enrollments.txt'de
    // basarili (FF degil) ise ders availableCourses'a girer. Secim sonrasi enrollments.txt'ye ":IP" ile yazilir.
    // Veri tipleri ayarlandi, fonksiyonlar sonra yazilacak.
public:
    CourseRegistrationService_Student();
    ~CourseRegistrationService_Student();
};

#endif // COURSEREGISTRATIONSERVICE_STUDENT_H
