#ifndef AGNOSERVICE_ACADEMICIAN_H
#define AGNOSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>

// NOT: Akademisyenin kendi AGNO'su olmaz; bu sinif yalnizca danismani oldugu
// ogrencinin AGNO'sunu goruntulemek icin kullanilacaksa tutulmalidir.
// Aksi halde kaldirilabilir veya "StudentAgnoViewerService" olarak adlandirilabilir.
class AgnoService_Academician {
private:
    std::string academicianId;                  // Danisman akademisyen ID'si
    std::string targetStudentId;                // AGNO'su hesaplanacak ogrenci numarasi
    std::vector<std::string> enrollmentsList;   // enrollments.txt: harf notlari
    std::vector<std::string> courseList;        // courses.txt: ders kredileri
    double calculatedAgno;                      // Hesaplanan genel ortalama (AGNO)

public:
    AgnoService_Academician();
    ~AgnoService_Academician();
};

#endif // AGNOSERVICE_ACADEMICIAN_H
