#ifndef EXAMSCHEDULESERVICE_STUDENT_H
#define EXAMSCHEDULESERVICE_STUDENT_H

// Kullanim:
// - Veri kaynaklari: data/enrollments.txt + data/exam_schedule.txt (dersKodu|sinavTuru|tarih|saat|derslik)
// - DataStorageManager icine examScheduleFilePath + examScheduleList eklenecek.
// - 1) enrollments.txt'den ogrencinin aktif (:IP) ders kodlarini bul.
// - 2) exam_schedule.txt'den sadece bu ders kodlarina ait sinavlari filtreleyip goster.
class ExamScheduleService_Student {
public:
    ExamScheduleService_Student();
    ~ExamScheduleService_Student();
};

#endif // EXAMSCHEDULESERVICE_STUDENT_H
