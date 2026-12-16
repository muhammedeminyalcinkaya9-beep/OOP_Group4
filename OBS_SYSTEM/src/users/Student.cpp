#include "Student.h"

Student::Student(std::string aID,
                 std::string ID,
                 std::string password,
                 std::string fullname,
                 std::string department)
    : User(ID, password, fullname, department),
      advisorID(aID) {
}

Student::~Student() {
}

std::string Student::getAdvisorID() const {
    return advisorID;
}

void Student::setAdvisorID(const std::string& aID) {
    advisorID = aID;
}

StudentLayer& Student::getStudentLayer() {
    return studentLayer;
}

const StudentLayer& Student::getStudentLayer() const {
    return studentLayer;
}

std::string Student::getRoleName() const {
    return "STUDENT";
}

std::string Student::viewGeneralInfo(DataStorageManager& storage, int simYear) {
    return studentLayer.getGeneralInfo(ID, storage, simYear);
}

std::string Student::viewAcademicCalendar(DataStorageManager& storage) {
    return studentLayer.getAcademicCalendar(storage);
}

std::string Student::viewAdvisorInfo(DataStorageManager& storage) {
    return studentLayer.getAdvisorInfo(ID, storage);
}

std::string Student::viewExamSchedule(DataStorageManager& storage) {
    return studentLayer.getExamSchedule(ID, storage);
}

std::string Student::viewCourseSchedule(DataStorageManager& storage) {
    return studentLayer.getCourseSchedule(ID, storage);
}

std::string Student::viewGrades(DataStorageManager& storage) {
    return studentLayer.getGrades(ID, storage);
}

std::string Student::viewGradesByCourse(std::string courseCode, DataStorageManager& storage) {
    return studentLayer.getGradesByCourse(ID, courseCode, storage);
}

std::vector<std::string> Student::getActiveCourseCodes(DataStorageManager& storage) {
    return studentLayer.getActiveCourseCodes(ID, storage);
}

std::string Student::viewAvailableCourses(DataStorageManager& storage) {
    return studentLayer.getAvailableCourses(ID, storage);
}

std::string Student::viewPendingCourses(DataStorageManager& storage) {
    return studentLayer.getPendingCourses(ID, storage);
}

bool Student::addCourseToSelection(std::string courseCode) {
    return studentLayer.addCourseToSelection(courseCode);
}

bool Student::removeCourseFromSelection(std::string courseCode) {
    return studentLayer.removeCourseFromSelection(courseCode);
}

bool Student::submitCourseRegistration(DataStorageManager& storage) {
    return studentLayer.submitCourseRegistration(storage);
}

std::string Student::viewSemesterGpas(DataStorageManager& storage) {
    return studentLayer.getSemesterGpas(ID, storage);
}

std::string Student::viewTranscript(DataStorageManager& storage) {
    return studentLayer.getTranscript(ID, storage);
}

double Student::calculateAgno(DataStorageManager& storage) {
    return studentLayer.getAgno(ID, storage);
}

std::string Student::viewAttendance(DataStorageManager& storage) {
    return studentLayer.getAttendance(ID, storage);
}

bool Student::changePassword(std::string oldPassword,
                             std::string newPassword,
                             DataStorageManager& storage) {
    return studentLayer.changePassword(ID, oldPassword, newPassword, storage);
}

void Student::addTodoTask(std::string task) {
    studentLayer.addTodoTask(task);
}

bool Student::removeTodoTask(int index) {
    return studentLayer.removeTodoTask(index);
}

std::string Student::viewTodoList() const {
    return studentLayer.getTodoList();
}
