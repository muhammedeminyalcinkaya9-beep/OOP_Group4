#ifndef ADVISORINFORMATIONSERVICE_STUDENT_H
#define ADVISORINFORMATIONSERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class AdvisorInformationService_Student {
private:
    std::string studentId;            // ID of the student whose advisor is queried
    std::string advisorID;            // Student's advisor ID (from users.txt)
    std::string advisorName;          // Full name of the advisor academician
    std::string advisorDepartment;    // Department of the advisor academician
    std::vector<std::string> usersList; // User lines from users.txt

    void parseAdvisorInfo(std::vector<std::string> usersList); // Resolves advisorID first, then advisor details

public:
    AdvisorInformationService_Student();
    ~AdvisorInformationService_Student();

    void loadAdvisorInfo(std::string id, DataStorageManager& storage); // Loads advisor information from storage
    std::string getFormattedInfo() const;                            // Returns formatted string for Qt UI display
};

#endif // ADVISORINFORMATIONSERVICE_STUDENT_H
