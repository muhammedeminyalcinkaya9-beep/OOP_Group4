#ifndef STUDENTTRANSCRIPTVIEWERSERVICE_ACADEMICIAN_H
#define STUDENTTRANSCRIPTVIEWERSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Danisman akademisyenin, danismani oldugu ogrencinin transkriptini goruntulemesi icindir.
class StudentTranscriptViewerService_Academician {
private:
    std::string academicianId;                  // Danisman akademisyen ID'si
    std::string targetStudentId;                // Transkripti goruntulenecek ogrenci numarasi
    std::vector<std::string> enrollmentsList;   // enrollments.txt: alinan dersler ve harf notlari
    std::vector<std::string> courseList;        // courses.txt: ders kredileri
    std::vector<std::string> courseCodes;       // Ders kodlari
    std::vector<std::string> letterGrades;      // courseCodes ile ayni sirada harf notlari
    std::vector<int> credits;                   // courseCodes ile ayni sirada krediler

    void parseCompletedCourses(const std::vector<std::string>& enrollmentsList);
    void matchCourseCredits(const std::vector<std::string>& courseList);

public:
    StudentTranscriptViewerService_Academician();
    ~StudentTranscriptViewerService_Academician();

    void loadStudentTranscript(std::string academicianId, std::string studentId, DataStorageManager& storage);
    std::string getFormattedStudentTranscript() const;
};

#endif // STUDENTTRANSCRIPTVIEWERSERVICE_ACADEMICIAN_H
