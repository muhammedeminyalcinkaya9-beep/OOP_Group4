#ifndef GENERALINFORMATIONSERVICE_ACADEMICIAN_H
#define GENERALINFORMATIONSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class GeneralInformationService_Academician {
private:
    std::string academicianId;
    std::string fullName;
    std::string department;
    int givenCourseCount;
    int adviseeCount;
    std::vector<std::string> usersList;
    std::vector<std::string> courseList;

    void parseAcademicianInfo(const std::vector<std::string>& usersList);
    void countGivenCourses(const std::vector<std::string>& courseList);
    void countAdvisees(const std::vector<std::string>& usersList);

public:
    GeneralInformationService_Academician();
    ~GeneralInformationService_Academician();

    void loadGeneralInfo(std::string id, DataStorageManager& storage);
    std::string getFormattedInfo() const;
};

#endif // GENERALINFORMATIONSERVICE_ACADEMICIAN_H
