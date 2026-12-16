#ifndef GENERALINFORMATIONSERVICE_STUDENT_H
#define GENERALINFORMATIONSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class GeneralInformationService_Student {
private:
    std::string studentId;         // Bilgileri cekilecek ogrencinin numarasi
    std::string fullName;          // users.txt'den gelen ad soyad
    std::string department;        // users.txt'den gelen bolum
    std::string classOfStudent;    // Hesaplanan sinif bilgisi (Hazirlik, 1. Sinif vb.)
    std::string registrationYear;  // Ogrenci numarasinin ilk 2 hanesinden cikarilan kayit yili
    int activeCourseCount;         // enrollments.txt'den sayilan bu donemki aktif ders (:IP) sayisi
    int currentYear;               // Simulasyon tarihinden gelen yil (sistem saati yerine)
    std::string prepStatus;        // users.txt'den gelen hazirlik durumu ("NO" veya gecis tarihi)
    std::vector<std::string> usersList;       // users.txt'den alinan ham kullanici satirlari
    std::vector<std::string> enrollmentsList; // enrollments.txt'den alinan ham ders kayit satirlari

    void parseUserInfo(std::vector<std::string> usersList);               // users.txt satirlarindan ogrenci bilgilerini ceker
    void parseActiveCourseCount(std::vector<std::string> enrollmentsList); // enrollments.txt'den aktif ders sayisini bulur
    std::string calculateClassLevel(std::string regYear, std::string prep); // Yil ve hazirlik durumuna gore sinifi hesaplar

public:
    GeneralInformationService_Student();
    ~GeneralInformationService_Student();

    void loadGeneralInfo(std::string id, DataStorageManager& storage, int simYear = 2026); // Storage'dan verileri alip tum alanlari doldurur
    std::string getFormattedInfo() const;                            // Qt ekraninda gostermek icin tum bilgileri tek metin yapar
};

#endif // GENERALINFORMATIONSERVICE_STUDENT_H
