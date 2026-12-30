#ifndef GENERALINFORMATIONSERVICE_STUDENT_H
#define GENERALINFORMATIONSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class GeneralInformationService_Student {
private:
    std::string studentId;         // ID of the student whose general info is retrieved
    std::string fullName;          // Full name from users.txt
    std::string department;        // Department from users.txt
    std::string classOfStudent;    // Calculated class level (Preparatory, 1st Year, etc.)
    std::string registrationYear;  // Admission year extracted from the first 2 digits of studentId
    int activeCourseCount;         // Count of active (:IP) courses this semester from enrollments.txt
    int currentYear;               // Year provided by simulation date (instead of system clock)
    std::string prepStatus;        // Preparatory status from users.txt ("NO" or completion date)
    std::vector<std::string> usersList;       // Raw user lines from users.txt
    std::vector<std::string> enrollmentsList; // Raw enrollment lines from enrollments.txt

    void parseUserInfo(std::vector<std::string> usersList);               // Extracts student fields from users.txt
    void parseActiveCourseCount(std::vector<std::string> enrollmentsList); // Counts active courses from enrollments.txt
    std::string calculateClassLevel(std::string regYear, std::string prep); // Calculates class level from admission year and prep status

public:
    GeneralInformationService_Student();
    ~GeneralInformationService_Student();

    void loadGeneralInfo(std::string id, DataStorageManager& storage, int simYear = 2026); // Populates all fields from storage
    std::string getFormattedInfo() const;                            // Formats all fields into a single string for Qt UI
};

#endif // GENERALINFORMATIONSERVICE_STUDENT_H
