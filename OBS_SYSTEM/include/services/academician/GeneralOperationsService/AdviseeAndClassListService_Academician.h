#ifndef ADVISEEANDCLASSLISTSERVICE_ACADEMICIAN_H
#define ADVISEEANDCLASSLISTSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Akademisyenin danismani oldugu ogrencileri ve verdigi derslerin sinif listelerini listeler.
class AdviseeAndClassListService_Academician {
private:
    std::string academicianId;
    std::vector<std::string> usersList;
    std::vector<std::string> enrollmentsList;
    std::vector<std::string> adviseeIds;
    std::vector<std::string> adviseeNames;

    void parseAdvisees(const std::vector<std::string>& usersList);

public:
    AdviseeAndClassListService_Academician();
    ~AdviseeAndClassListService_Academician();

    void loadAdvisees(std::string id, DataStorageManager& storage);
    std::string getFormattedAdvisees() const;
    std::string getFormattedClassList(std::string courseCode, DataStorageManager& storage) const;
};

#endif // ADVISEEANDCLASSLISTSERVICE_ACADEMICIAN_H
