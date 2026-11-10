Öğrenci Bilgi Sistemi (OBS)

Bu proje, C++ ile geliştirilen Öğrenci Bilgi Sistemi (OBS) mimarisini içermektedir.

Project Structure
```text
obs-system/
│
├── CMakeLists.txt                         # Derleme yapılandırma dosyası (CMake)
├── README.md                              # Proje dokümantasyonu ve açıklama
│
├── data/                                  # Kalıcı .txt veri depoları
│   ├── users.txt                          # Kullanıcı kimlik verileri
│   ├── grades.txt                         # Not kayıtları
│   ├── courses.txt                        # Ders listesi ve dönem bilgileri
│   ├── enrollments.txt                    # Ders seçimleri ve onay kayıtları
│   └── attendance.txt                     # Devamsızlık kayıtları
│
├── include/                               # Başlık dosyaları (.h)
│   │
│   ├── users/                             # 1. Kullanıcı Modelleri
│   │   ├── User.h
│   │   ├── Student.h
│   │   └── Academician.h
│   │
│   ├── gui/                               # 2. GUI Arayüz Katmanı
│   │   ├── AuthFrame.h
│   │   ├── StudentMainFrame.h
│   │   └── AcademicianMainFrame.h
│   │
│   ├── auth/                              # 3. Kimlik Doğrulama Katmanı
│   │   └── AuthenticationLayer.h
│   │
│   ├── layers/                            # 4. Katmanlar (Layers)
│   │   ├── StudentLayer.h
│   │   └── AcademicianLayer.h
│   │
│   ├── services/                          # 5. İş Mantığı Servisleri
│   │   │
│   │   ├── student/
│   │   │   ├── GeneralOperationsService_Student.h       # Ana Servis
│   │   │   ├── CourseAndSemesterService_Student.h       # Ana Servis
│   │   │   ├── UserService_Student.h                    # Ana Servis
│   │   │   │
│   │   │   ├── GeneralInformationService_Student.h      # Alt Servisler
│   │   │   ├── AcademicCalendarService_Student.h
│   │   │   ├── AdvisorInformationService_Student.h
│   │   │   ├── ExamScheduleService_Student.h
│   │   │   ├── ScheduleService_Student.h
│   │   │   ├── GradeInformationService_Student.h
│   │   │   ├── CourseRegistrationService_Student.h
│   │   │   ├── SemesterGpaService_Student.h
│   │   │   ├── TranscriptService_Student.h
│   │   │   ├── AttendanceService_Student.h
│   │   │   ├── PasswordChangeService_Student.h
│   │   │   └── TodoListService_Student.h
│   │   │
│   │   └── academician/
│   │       ├── GeneralOperationsService_Academician.h   # Ana Servis
│   │       ├── CourseAndSemesterService_Academician.h   # Ana Servis
│   │       ├── UserService_Academician.h                # Ana Servis
│   │       │
│   │       ├── GeneralInformationService_Academician.h  # Alt Servisler
│   │       ├── AcademicCalendarService_Academician.h
│   │       ├── AdvisorInformationService_Academician.h
│   │       ├── ExamScheduleService_Academician.h
│   │       ├── ScheduleService_Academician.h
│   │       ├── GradeService_Academician.h
│   │       ├── CourseRegistrationService_Academician.h
│   │       ├── AgnoService_Academician.h
│   │       ├── TranscriptService_Academician.h
│   │       ├── AttendanceService_Academician.h
│   │       ├── PasswordChangeService_Academician.h
│   │       └── TodoListService_Academician.h
│   │
│   └── storage/                           # 6. Veri Depolama Katmanı
│       ├── DataStorageManager.h
│       ├── UserStorage.h
│       ├── GradeStorage.h
│       ├── CourseStorage.h
│       └── AttendanceStorage.h
│
└── src/                                   # Kaynak kod dosyaları (.cpp)
    │
    ├── main.cpp
    │
    ├── users/
    │   ├── User.cpp
    │   ├── Student.cpp
    │   └── Academician.cpp
    │
    ├── gui/
    │   ├── AuthFrame.cpp
    │   ├── StudentMainFrame.cpp
    │   └── AcademicianMainFrame.cpp
    │
    ├── auth/
    │   └── AuthenticationLayer.cpp
    │
    ├── layers/
    │   ├── StudentLayer.cpp
    │   └── AcademicianLayer.cpp
    │
    ├── services/
    │   │
    │   ├── student/
    │   │   ├── GeneralOperationsService_Student.cpp
    │   │   ├── CourseAndSemesterService_Student.cpp
    │   │   ├── UserService_Student.cpp
    │   │   ├── GeneralInformationService_Student.cpp
    │   │   ├── AcademicCalendarService_Student.cpp
    │   │   ├── AdvisorInformationService_Student.cpp
    │   │   ├── ExamScheduleService_Student.cpp
    │   │   ├── ScheduleService_Student.cpp
    │   │   ├── GradeInformationService_Student.cpp
    │   │   ├── CourseRegistrationService_Student.cpp
    │   │   ├── SemesterGpaService_Student.cpp
    │   │   ├── TranscriptService_Student.cpp
    │   │   ├── AttendanceService_Student.cpp
    │   │   ├── PasswordChangeService_Student.cpp
    │   │   └── TodoListService_Student.cpp
    │   │
    │   └── academician/
    │       ├── GeneralOperationsService_Academician.cpp
    │       ├── CourseAndSemesterService_Academician.cpp
    │       ├── UserService_Academician.cpp
    │       ├── GeneralInformationService_Academician.cpp
    │       ├── AcademicCalendarService_Academician.cpp
    │       ├── AdvisorInformationService_Academician.cpp
    │       ├── ExamScheduleService_Academician.cpp
    │       ├── ScheduleService_Academician.cpp
    │       ├── GradeService_Academician.cpp
    │       ├── CourseRegistrationService_Academician.cpp
    │       ├── AgnoService_Academician.cpp
    │       ├── TranscriptService_Academician.cpp
    │       ├── AttendanceService_Academician.cpp
    │       ├── PasswordChangeService_Academician.cpp
    │       └── TodoListService_Academician.cpp
    │
    └── storage/
        ├── DataStorageManager.cpp
        ├── UserStorage.cpp
        ├── GradeStorage.cpp
        ├── CourseStorage.cpp
        └── AttendanceStorage.cpp
```

## Proje Yapısı

- `data/`: Kalıcı veri dosyaları (.txt)
- `include/`: Başlık dosyaları (.h)
- `src/`: Kaynak kod dosyaları (.cpp)
- `CMakeLists.txt`: CMake yapılandırması


```text
__!!!!!!!!Qt ile açarken projedeki CMakeLists.txt seçip öyle açılcak!!!!!!__
__!!!!!!!!Qt ile açarken projedeki CMakeLists.txt seçip öyle açılcak!!!!!!__
__!!!!!!!!Qt ile açarken projedeki CMakeLists.txt seçip öyle açılcak!!!!!!__
__!!!!!!!!Qt ile açarken projedeki CMakeLists.txt seçip öyle açılcak!!!!!!__
__!!!!!!!!Qt ile açarken projedeki CMakeLists.txt seçip öyle açılcak!!!!!!__
```

### 1. data/ Klasöründeki TXT Dosyalarını Okuma (En Kritik Nokta)
  Qt Creator projeyi derlerken proje klasörünün dışında ayrı bir build/... klasörü oluşturur.
  Backend'de data/users.txt gibi dosyaları okumaya çalıştığında "dosya bulunamadı" hatası almamak için
  şimdiden CMakeLists.txt dosyasının en altına şu satırı ekleyebilirsin:

    # data klasörünü derleme (build) klasörüne otomatik kopyalar
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/data DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
  Veya Qt Creator'da sol menüden Projects (Projeler) -> Run (Çalıştır) sekmesinde "Working directory"
  (Çalışma dizini) kısmını doğrudan proje klasörün olarak ayarlayabilirsin.
  ──────
    Yapıldı.
 
 
 
 
 Eğer gui çalıştırılcaksa bu ayar yapılmalı
  ### 2. GUI Ekibi Qt Ekranlarını Yazmaya Başladığında

  Şu an projen saf C++ olarak derleniyor. GUI tarafında Qt pencereleri (QMainWindow, butonlar, formlar vb.)
  eklenmeye başladığı an CMakeLists.txt dosyana şu satırları eklemeniz yeterli olacak:

    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)
    set(CMAKE_AUTOUIC ON)

    find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

    target_link_libraries(obs_system PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
  ──────
  Şu aşamada backend servislerini, storage işlemlerini ve modelleri yazmaya doğrudan başlayabilirsin! Kolay
  gelsin.

