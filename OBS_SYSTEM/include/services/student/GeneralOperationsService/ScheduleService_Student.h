#ifndef SCHEDULESERVICE_STUDENT_H
#define SCHEDULESERVICE_STUDENT_H
// Kullanim:
// - Veri kaynaklari: data/enrollments.txt + data/schedule.txt (dersKodu|gun|saat|derslik)
// - DataStorageManager icine scheduleFilePath + scheduleList eklenecek.
// - 1) enrollments.txt'den ogrencinin aktif (:IP) ders kodlarini cek.
// - 2) schedule.txt'den sadece bu derslerin gun/saat/derslik satirlarini filtreleyip goster.
class ScheduleService_Student {
public:
    ScheduleService_Student();
    ~ScheduleService_Student();
};

#endif // SCHEDULESERVICE_STUDENT_H
