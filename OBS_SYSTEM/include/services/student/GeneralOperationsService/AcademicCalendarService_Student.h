#ifndef ACADEMICCALENDARSERVICE_STUDENT_H
#define ACADEMICCALENDARSERVICE_STUDENT_H


// Kullanim:
// - Veri kaynagi: data/academic_calendar.txt (tarih|etkinlik|donem)
// - DataStorageManager icine academicCalendarFilePath + academicCalendarList eklenecek.
// - Ogrenciye bagli degil; tum satirlari '|' ile bolup listelemek yeterli.
class AcademicCalendarService_Student {
public:
    AcademicCalendarService_Student();
    ~AcademicCalendarService_Student();
};

#endif // ACADEMICCALENDARSERVICE_STUDENT_H
