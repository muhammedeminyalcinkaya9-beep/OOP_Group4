#ifndef ADVISORINFORMATIONSERVICE_STUDENT_H
#define ADVISORINFORMATIONSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class AdvisorInformationService_Student {
private:
    std::string studentId;            // Danismani aranacak ogrencinin numarasi
    std::string advisorID;            // Ogrencinin danisman ID'si (users.txt)
    std::string advisorName;          // Danisman akademisyenin ad soyadi
    std::string advisorDepartment;    // Danisman akademisyenin bolumu
    std::vector<std::string> usersList; // users.txt'den alinan kullanici satirlari

    void parseAdvisorInfo(std::vector<std::string> usersList); // Once advisorID'yi, sonra akademisyen bilgisini ceker

public:
    AdvisorInformationService_Student();
    ~AdvisorInformationService_Student();

    void loadAdvisorInfo(std::string id, DataStorageManager& storage); // Storage'dan veriyi alip danisman bilgisini yukler
    std::string getFormattedInfo() const;                            // Qt ekraninda gostermek icin tek metin dondurur
};

#endif // ADVISORINFORMATIONSERVICE_STUDENT_H
