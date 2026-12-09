# Project Stage 3 – Updated Class Diagrams (Mermaid)

These diagrams are synchronized with the actual Qt/C++ codebase (`include/gui/*.h`, `src/gui/*.cpp`, `qml/*.qml`) and updated `data/*.txt` file schemas (`users.txt`, `courses.txt`, `enrollments.txt`, `grades.txt`, `attendance.txt`). `DataStorageManager` connects directly to the five `.txt` data files without separate per-file storage classes (41 classes total).

> Tip for Word Report (PS3): Paste each Mermaid block into [mermaid.live](https://mermaid.live/) to export crisp PNG/SVG figures for your report.

---

## Figure 1: Complete System Overview (All Relations Without Internal Details)

```mermaid
classDiagram
    User <|-- Student
    User <|-- Academician
    Student ..> AuthenticationLayer : authenticates
    Academician ..> AuthenticationLayer : authenticates

    QObject <|-- FrameCaller
    QObject <|-- AuthFrame
    QObject <|-- StudentMainFrame
    QObject <|-- AcademicianMainFrame

    AuthFrame --> FrameCaller : navigates via
    AuthFrame *-- AuthenticationLayer : uses
    StudentMainFrame --> AuthFrame : logout via
    AcademicianMainFrame --> AuthFrame : logout via
    StudentMainFrame *-- StudentLayer : delegates
    AcademicianMainFrame *-- AcademicianLayer : delegates

    StudentLayer *-- GeneralOperationsService_Student
    StudentLayer *-- CourseAndSemesterService_Student
    StudentLayer *-- UserService_Student

    GeneralOperationsService_Student --> GeneralInformationService_Student
    GeneralOperationsService_Student --> AcademicCalendarService_Student
    GeneralOperationsService_Student --> AdvisorInformationService_Student
    GeneralOperationsService_Student --> ExamScheduleService_Student
    GeneralOperationsService_Student --> ScheduleService_Student

    CourseAndSemesterService_Student --> GradeInformationService_Student
    CourseAndSemesterService_Student --> CourseRegistrationService_Student
    CourseAndSemesterService_Student --> SemesterGpaService_Student
    CourseAndSemesterService_Student --> TranscriptService_Student
    CourseAndSemesterService_Student --> AttendanceService_Student

    UserService_Student --> PasswordChangeService_Student
    UserService_Student --> TodoListService_Student

    AcademicianLayer *-- GeneralOperationsService_Academician
    AcademicianLayer *-- CourseAndSemesterService_Academician
    AcademicianLayer *-- UserService_Academician

    GeneralOperationsService_Academician --> GeneralInformationService_Academician
    GeneralOperationsService_Academician --> AcademicCalendarService_Academician
    GeneralOperationsService_Academician --> AdvisorInformationService_Academician
    GeneralOperationsService_Academician --> ExamScheduleService_Academician
    GeneralOperationsService_Academician --> ScheduleService_Academician

    CourseAndSemesterService_Academician --> GradeService_Academician
    CourseAndSemesterService_Academician --> CourseRegistrationService_Academician
    CourseAndSemesterService_Academician --> AgnoService_Academician
    CourseAndSemesterService_Academician --> TranscriptService_Academician
    CourseAndSemesterService_Academician --> AttendanceService_Academician

    UserService_Academician --> PasswordChangeService_Academician
    UserService_Academician --> TodoListService_Academician

    class UsersTxt["users.txt"] { <<TXT File>> }
    class CoursesTxt["courses.txt"] { <<TXT File>> }
    class EnrollmentsTxt["enrollments.txt"] { <<TXT File>> }
    class GradesTxt["grades.txt"] { <<TXT File>> }
    class AttendanceTxt["attendance.txt"] { <<TXT File>> }

    DataStorageManager ..> UsersTxt : reads / writes
    DataStorageManager ..> CoursesTxt : reads / writes
    DataStorageManager ..> EnrollmentsTxt : reads / writes
    DataStorageManager ..> GradesTxt : reads / writes
    DataStorageManager ..> AttendanceTxt : reads / writes

    AuthenticationLayer ..> DataStorageManager : uses
    GeneralInformationService_Student ..> DataStorageManager
    AcademicCalendarService_Student ..> DataStorageManager
    AdvisorInformationService_Student ..> DataStorageManager
    ExamScheduleService_Student ..> DataStorageManager
    ScheduleService_Student ..> DataStorageManager
    GradeInformationService_Student ..> DataStorageManager
    CourseRegistrationService_Student ..> DataStorageManager
    SemesterGpaService_Student ..> DataStorageManager
    TranscriptService_Student ..> DataStorageManager
    AttendanceService_Student ..> DataStorageManager
    PasswordChangeService_Student ..> DataStorageManager
    TodoListService_Student ..> DataStorageManager

    GeneralInformationService_Academician ..> DataStorageManager
    AcademicCalendarService_Academician ..> DataStorageManager
    AdvisorInformationService_Academician ..> DataStorageManager
    ExamScheduleService_Academician ..> DataStorageManager
    ScheduleService_Academician ..> DataStorageManager
    GradeService_Academician ..> DataStorageManager
    CourseRegistrationService_Academician ..> DataStorageManager
    AgnoService_Academician ..> DataStorageManager
    TranscriptService_Academician ..> DataStorageManager
    AttendanceService_Academician ..> DataStorageManager
    PasswordChangeService_Academician ..> DataStorageManager
    TodoListService_Academician ..> DataStorageManager
```

---

## Figure 2: User Models, Authentication & GUI Navigation Layer (Detailed)

```mermaid
classDiagram
    class User {
        <<Abstract>>
        #String userId
        #String role
        #String password
        #String fullName
        #String department
        +getUserId() String
        +getRole() String
        +getFullName() String
        +getDepartment() String
        +getRoleName()* String
        +printDetails()* void
    }

    class Student {
        -String advisorId
        -double gpa
        +getAdvisorId() String
        +getGpa() double
        +setGpa(double gpa) void
        +getRoleName() String
        +printDetails() void
    }

    class Academician {
        -String title
        +getTitle() String
        +getRoleName() String
        +printDetails() void
    }

    class AuthenticationLayer {
        -DataStorageManager& storage
        +login(String userId, String password, String role) bool
        +hashPassword(String raw) String
        +verifyPassword(String raw, String stored) bool
    }

    class QObject {
        <<Qt Framework>>
    }

    class FrameCaller {
        <<GUI Navigation>>
        -QString m_currentPage
        +currentPage() QString
        +showHome() void
        +showStudentLogin() void
        +showAcademicianLogin() void
        +showStudentDashboard() void
        +showAcademicianDashboard() void
        -changePage(QString page) void
    }

    class AuthFrame {
        <<GUI Frame>>
        -FrameCaller& m_frameCaller
        -AuthenticationLayer m_authLayer
        -QString m_selectedRole
        -QString m_currentUserId
        -QString m_errorMessage
        +selectedRole() QString
        +currentUserId() QString
        +errorMessage() QString
        +selectRole(QString role) void
        +onLoginButtonClick(QString userId, QString password) void
        +goBack() void
        +logout() void
        -setErrorMessage(QString message) void
    }

    class StudentMainFrame {
        <<GUI Frame>>
        -AuthFrame& m_authFrame
        -StudentLayer m_studentLayer
        -QString m_activeMenu
        -QString m_contentText
        +activeMenu() QString
        +contentText() QString
        +onMenuSelected(QString menuName) void
        +onLogoutClicked() void
        -setContentText(QString text) void
    }

    class AcademicianMainFrame {
        <<GUI Frame>>
        -AuthFrame& m_authFrame
        -AcademicianLayer m_academicianLayer
        -QString m_activeMenu
        -QString m_contentText
        +activeMenu() QString
        +contentText() QString
        +onMenuSelected(QString menuName) void
        +onLogoutClicked() void
        -setContentText(QString text) void
    }

    User <|-- Student
    User <|-- Academician
    Student ..> AuthenticationLayer : authenticates
    Academician ..> AuthenticationLayer : authenticates
    QObject <|-- FrameCaller
    QObject <|-- AuthFrame
    QObject <|-- StudentMainFrame
    QObject <|-- AcademicianMainFrame
    AuthFrame --> FrameCaller : navigates via
    AuthFrame *-- AuthenticationLayer : authenticates via
    StudentMainFrame --> AuthFrame : logout via
    AcademicianMainFrame --> AuthFrame : logout via
```

---

## Figure 3: Student Facade & Student Services Layer (Detailed)

```mermaid
classDiagram
    class StudentLayer {
        <<Facade>>
        -GeneralOperationsService_Student generalOps
        -CourseAndSemesterService_Student courseOps
        -UserService_Student userOps
        +generalOperations() GeneralOperationsService_Student&
        +courseAndSemester() CourseAndSemesterService_Student&
        +userService() UserService_Student&
    }

    class GeneralOperationsService_Student {
        <<Main Service>>
        +getGeneralInfo(String studentId) String
        +getAcademicCalendar() String
        +getAdvisorInfo(String studentId) String
        +getExamSchedule(String studentId) String
        +getCourseSchedule(String studentId) String
    }

    class CourseAndSemesterService_Student {
        <<Main Service>>
        +getGrades(String studentId) String
        +registerCourse(String studentId, String courseCode) bool
        +getSemesterGpa(String studentId) double
        +getTranscript(String studentId) String
        +getAttendance(String studentId) String
    }

    class UserService_Student {
        <<Main Service>>
        +changePassword(String studentId, String oldPass, String newPass) bool
        +getTodoList(String studentId) String
    }

    class GeneralInformationService_Student { +viewGeneralInfo(String studentId) String }
    class AcademicCalendarService_Student { +viewAcademicCalendar() String }
    class AdvisorInformationService_Student { +viewAdvisorInfo(String studentId) String }
    class ExamScheduleService_Student { +viewExamSchedule(String studentId) String }
    class ScheduleService_Student { +viewCourseSchedule(String studentId) String }

    class GradeInformationService_Student {
        +viewGrades(String studentId) String
        +viewGradesByExamType(String studentId, String courseCode) String
    }
    class CourseRegistrationService_Student {
        +listAvailableCourses() String
        +checkPrerequisites(String studentId, String courseCode) bool
        +checkQuota(String courseCode) bool
        +registerCourse(String studentId, String courseCode) bool
    }
    class SemesterGpaService_Student {
        +calculateSemesterGPA(String studentId) double
        +viewSemesterGPA(String studentId) String
    }
    class TranscriptService_Student {
        +viewTranscript(String studentId) String
        +calculateAGNO(String studentId) double
    }
    class AttendanceService_Student { +viewAttendance(String studentId) String }

    class PasswordChangeService_Student {
        +changePassword(String studentId, String oldPass, String newPass) bool
    }
    class TodoListService_Student {
        +viewTodoList(String studentId) String
        +addTask(String studentId, String task) void
    }

    StudentLayer *-- GeneralOperationsService_Student
    StudentLayer *-- CourseAndSemesterService_Student
    StudentLayer *-- UserService_Student

    GeneralOperationsService_Student --> GeneralInformationService_Student
    GeneralOperationsService_Student --> AcademicCalendarService_Student
    GeneralOperationsService_Student --> AdvisorInformationService_Student
    GeneralOperationsService_Student --> ExamScheduleService_Student
    GeneralOperationsService_Student --> ScheduleService_Student

    CourseAndSemesterService_Student --> GradeInformationService_Student
    CourseAndSemesterService_Student --> CourseRegistrationService_Student
    CourseAndSemesterService_Student --> SemesterGpaService_Student
    CourseAndSemesterService_Student --> TranscriptService_Student
    CourseAndSemesterService_Student --> AttendanceService_Student

    UserService_Student --> PasswordChangeService_Student
    UserService_Student --> TodoListService_Student
```

---

## Figure 4: Academician Facade & Academician Services Layer (Detailed)

```mermaid
classDiagram
    class AcademicianLayer {
        <<Facade>>
        -GeneralOperationsService_Academician generalOps
        -CourseAndSemesterService_Academician courseOps
        -UserService_Academician userOps
        +generalOperations() GeneralOperationsService_Academician&
        +courseAndSemester() CourseAndSemesterService_Academician&
        +userService() UserService_Academician&
    }

    class GeneralOperationsService_Academician {
        <<Main Service>>
        +getGeneralInfo(String academicianId) String
        +getAcademicCalendar() String
        +getAdvisees(String academicianId) String
        +getExamSchedule(String academicianId) String
        +getCourseSchedule(String academicianId) String
    }

    class CourseAndSemesterService_Academician {
        <<Main Service>>
        +enterGrade(String courseCode, String examType, String studentId, double score) bool
        +approveRegistration(String studentId, String courseCode) bool
        +getStudentAGNO(String studentId) double
        +getStudentTranscript(String studentId) String
        +recordAttendance(String courseCode, String studentId, int absences) bool
    }

    class UserService_Academician {
        <<Main Service>>
        +changePassword(String academicianId, String oldPass, String newPass) bool
        +getTodoList(String academicianId) String
    }

    class GeneralInformationService_Academician { +viewGeneralInfo(String academicianId) String }
    class AcademicCalendarService_Academician { +viewAcademicCalendar() String }
    class AdvisorInformationService_Academician {
        +viewAdvisees(String academicianId) String
        +viewClassList(String courseCode) String
    }
    class ExamScheduleService_Academician { +viewExamSchedule(String academicianId) String }
    class ScheduleService_Academician { +viewCourseSchedule(String academicianId) String }

    class GradeService_Academician {
        +enterGrade(String courseCode, String examType, String studentId, double score) bool
        +assignLetterGrade(String studentId, String courseCode, String letterGrade) bool
    }
    class CourseRegistrationService_Academician {
        +viewPendingRegistrations(String academicianId) String
        +approveCourseRegistration(String studentId, String courseCode) bool
    }
    class AgnoService_Academician { +viewStudentAGNO(String studentId) double }
    class TranscriptService_Academician { +viewStudentTranscript(String studentId) String }
    class AttendanceService_Academician {
        +recordAttendance(String courseCode, String studentId, int absences) bool
    }

    class PasswordChangeService_Academician {
        +changePassword(String academicianId, String oldPass, String newPass) bool
    }
    class TodoListService_Academician {
        +viewTodoList(String academicianId) String
        +addTask(String academicianId, String task) void
    }

    AcademicianLayer *-- GeneralOperationsService_Academician
    AcademicianLayer *-- CourseAndSemesterService_Academician
    AcademicianLayer *-- UserService_Academician

    GeneralOperationsService_Academician --> GeneralInformationService_Academician
    GeneralOperationsService_Academician --> AcademicCalendarService_Academician
    GeneralOperationsService_Academician --> AdvisorInformationService_Academician
    GeneralOperationsService_Academician --> ExamScheduleService_Academician
    GeneralOperationsService_Academician --> ScheduleService_Academician

    CourseAndSemesterService_Academician --> GradeService_Academician
    CourseAndSemesterService_Academician --> CourseRegistrationService_Academician
    CourseAndSemesterService_Academician --> AgnoService_Academician
    CourseAndSemesterService_Academician --> TranscriptService_Academician
    CourseAndSemesterService_Academician --> AttendanceService_Academician

    UserService_Academician --> PasswordChangeService_Academician
    UserService_Academician --> TodoListService_Academician
```

---

## Figure 5: Data Storage Layer (`DataStorageManager` & `.txt` Files)

```mermaid
classDiagram
    class DataStorageManager {
        <<Storage Manager>>
        -String usersFilePath
        -String coursesFilePath
        -String enrollmentsFilePath
        -String gradesFilePath
        -String attendanceFilePath
        +loadAll() void
        +findUserById(String userId) User*
        +findAdvisees(String advisorId) vector~Student~
        +updatePassword(String userId, String newPassword) bool
        +getAllCourses() vector~String~
        +getPrerequisites(String courseCode) vector~String~
        +getQuota(String courseCode) int
        +getStudentEnrollments(String studentId) vector~String~
        +addEnrollment(String studentId, String courseCode, String status) bool
        +updateLetterGrade(String studentId, String courseCode, String letterGrade) bool
        +getGradesByStudent(String studentId) vector~String~
        +setGrade(String courseCode, String examType, String studentId, double score) bool
        +getAbsences(String courseCode, String studentId) int
        +setAbsences(String courseCode, String studentId, int count) bool
    }

    class UsersTxt["users.txt"] {
        <<TXT File>>
        role, id, password, fullName, dept, advisorId
    }
    class CoursesTxt["courses.txt"] {
        <<TXT File>>
        courseCode, name, credit, quota, instructorId, prereq
    }
    class EnrollmentsTxt["enrollments.txt"] {
        <<TXT File>>
        studentId, courseCode, letterGrade_or_IP
    }
    class GradesTxt["grades.txt"] {
        <<TXT File>>
        courseCode, examType, studentId, score
    }
    class AttendanceTxt["attendance.txt"] {
        <<TXT File>>
        courseCode, studentId, absenceCount
    }

    DataStorageManager ..> UsersTxt : reads / writes
    DataStorageManager ..> CoursesTxt : reads / writes
    DataStorageManager ..> EnrollmentsTxt : reads / writes
    DataStorageManager ..> GradesTxt : reads / writes
    DataStorageManager ..> AttendanceTxt : reads / writes
```
