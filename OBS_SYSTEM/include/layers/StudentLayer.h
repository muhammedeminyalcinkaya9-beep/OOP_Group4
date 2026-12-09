#ifndef STUDENTLAYER_H
#define STUDENTLAYER_H

#include "GeneralOperationsService_Student.h"
#include "CourseAndSemesterService_Student.h"
// NOT: UserService_Student su an parametreli constructor (pcs_s, tls_s, dtm) aldigi icin
// StudentLayer'a doğrudan uye olarak eklenmedi; dtm baglantisi yapildiginda buraya eklenecek.

class StudentLayer {
private:
    GeneralOperationsService_Student generalOpsService;
    CourseAndSemesterService_Student courseAndSemesterService;

public:
    StudentLayer();
    ~StudentLayer();
};

#endif // STUDENTLAYER_H
