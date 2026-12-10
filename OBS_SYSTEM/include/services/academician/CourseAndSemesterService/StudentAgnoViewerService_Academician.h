#ifndef STUDENTAGNOVIEWERSERVICE_ACADEMICIAN_H
#define STUDENTAGNOVIEWERSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Danisman akademisyenin, danismani oldugu ogrencinin AGNO'sunu hesaplayip goruntulemesi icindir.
class StudentAgnoViewerService_Academician {
private:
    std::string academicianId;                  // Danisman akademisyen ID'si
    std::string targetStudentId;                // AGNO'su hesaplanacak ogrenci numarasi
    std::vector<std::string> enrollmentsList;   // enrollments.txt: harf notlari
    std::vector<std::string> courseList;        // courses.txt: ders kredileri
    double calculatedAgno;                      // Hesaplanan genel ortalama (AGNO)

    double letterGradeToPoint(std::string letterGrade) const;
    void computeAgno();

public:
    StudentAgnoViewerService_Academician();
    ~StudentAgnoViewerService_Academician();

    double calculateStudentAgno(std::string academicianId, std::string studentId, DataStorageManager& storage);
    double getCalculatedAgno() const;
    std::string getFormattedStudentAgno() const;
};

#endif // STUDENTAGNOVIEWERSERVICE_ACADEMICIAN_H
