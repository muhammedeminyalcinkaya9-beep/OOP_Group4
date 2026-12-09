#ifndef TRANSCRIPTSERVICE_ACADEMICIAN_H
#define TRANSCRIPTSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>

// NOT: Akademisyenin kendi transkripti olmaz; bu sinif danismani oldugu ogrencinin
// transkriptini goruntulemek icindir. Kullanilmayacaksa kaldirilabilir.
class TranscriptService_Academician {
private:
    std::string academicianId;                  // Danisman akademisyen ID'si
    std::string targetStudentId;                // Transkripti goruntulenecek ogrenci numarasi
    std::vector<std::string> enrollmentsList;   // enrollments.txt: alinan dersler ve harf notlari
    std::vector<std::string> courseList;        // courses.txt: ders kredileri
    std::vector<std::string> courseCodes;       // Ders kodlari
    std::vector<std::string> letterGrades;      // courseCodes ile ayni sirada harf notlari
    std::vector<int> credits;                   // courseCodes ile ayni sirada krediler

public:
    TranscriptService_Academician();
    ~TranscriptService_Academician();
};

#endif // TRANSCRIPTSERVICE_ACADEMICIAN_H
