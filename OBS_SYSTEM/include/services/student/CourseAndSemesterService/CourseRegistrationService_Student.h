#ifndef COURSEREGISTRATIONSERVICE_STUDENT_H
#define COURSEREGISTRATIONSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class CourseRegistrationService_Student {
private:
    std::string studentId;                       // Ders sececek ogrencinin numarasi
    std::vector<std::string> courseList;         // courses.txt: dersKodu|dersAdi|kredi|kontenjan|akademisyenId|onKosul
    std::vector<std::string> enrollmentsList;    // enrollments.txt: ogrencinin gecmis/aktif dersleri ve notlari
    std::vector<std::string> availableCourses;   // Ogrencinin alabilecegi dersler (on kosulu saglanmis, daha once gecmemis)
    std::vector<std::string> selectedCourses;    // Ogrencinin bu donem sectigi dersler (kayit onaya gidecek)
    std::vector<std::string> pendingCourses;     // Danisman onayi bekleyen (:PENDING) ders kodlari

    bool checkPrerequisites(std::string prereqField) const; // On kosul ders(ler)i gecilmis mi kontrol eder
    bool checkQuota(std::string courseCode) const;          // Dersin kontenjani uygun mu kontrol eder
    bool isAlreadyPassedOrTaken(std::string courseCode) const; // Daha once gecilmis veya aktif aliniyor mu
    void filterAvailableCourses();                          // Acilan derslerden uygun olanlari availableCourses'a doldurur
    void parsePendingCourses();                             // enrollmentsList icinden :PENDING dersleri ayiklar

public:
    CourseRegistrationService_Student();
    ~CourseRegistrationService_Student();

    void loadAvailableCourses(std::string id, DataStorageManager& storage); // Uygun dersleri yukler ve filtreler
    void loadPendingCourses(std::string id, DataStorageManager& storage);   // Onay bekleyen dersleri yukler
    bool addCourseToSelection(std::string courseCode);                      // Secilen dersler listesine ders ekler
    bool removeCourseFromSelection(std::string courseCode);                 // Secilen dersler listesinden ders cikarir
    bool submitRegistration(DataStorageManager& storage);                   // Secilen dersleri enrollments.txt'ye (:PENDING) yazar
    const std::vector<std::string>& getAvailableCourses() const;
    const std::vector<std::string>& getSelectedCourses() const;
    const std::vector<std::string>& getPendingCourses() const;
    std::string getFormattedAvailableCourses() const;                       // Qt ekraninda gostermek icin tek metin dondurur
    std::string getFormattedPendingCourses() const;                         // Onay bekleyen dersleri tek metin dondurur
};

#endif // COURSEREGISTRATIONSERVICE_STUDENT_H
