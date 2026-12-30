#ifndef TRANSCRIPTSERVICE_STUDENT_H
#define TRANSCRIPTSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class TranscriptService_Student {
private:
    std::string studentId;                     // ID of the student whose transcript is generated
    std::vector<std::string> enrollmentsList;  // enrollments.txt: studentId->COURSE:GRADE->...
    std::vector<std::string> courseList;       // courses.txt: used for course credit lookup
    std::vector<std::string> courseCodes;      // Completed courses on the transcript (excluding IP/PENDING)
    std::vector<std::string> letterGrades;     // Letter grades aligned with courseCodes (AA, BA, ...)
    std::vector<int> credits;                  // Credits aligned with courseCodes

    void parseCompletedCourses(const std::vector<std::string>& enrollmentsList); // Extracts completed course:grade pairs
    void matchCourseCredits(const std::vector<std::string>& courseList);         // Matches course credits from courses.txt
    double letterGradeToPoint(std::string letterGrade) const;                    // Converts letter grade to 4.0 scale point

public:
    TranscriptService_Student();
    ~TranscriptService_Student();

    void loadTranscript(std::string id, DataStorageManager& storage); // Loads transcript data
    double calculateAgno() const;                                     // Calculates cumulative GPA (CGPA) from completed courses
    int getTotalCompletedCredits() const;                             // Returns total completed credits
    std::string getFormattedTranscript() const;                       // Returns formatted string for Qt UI display
};

#endif // TRANSCRIPTSERVICE_STUDENT_H
