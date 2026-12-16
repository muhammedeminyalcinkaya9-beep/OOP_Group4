#ifndef ADVISEELISTSERVICE_ACADEMICIAN_H
#define ADVISEELISTSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

// Akademisyenin danismani oldugu ogrencileri (advisee list) listeler.
class AdviseeListService_Academician {
private:
    std::string academicianId;
    std::vector<std::string> usersList;
    std::vector<std::string> adviseeIds;
    std::vector<std::string> adviseeNames;

    void parseAdvisees(const std::vector<std::string>& usersList);

public:
    AdviseeListService_Academician();
    ~AdviseeListService_Academician();

    void loadAdvisees(std::string id, DataStorageManager& storage);
    std::string getFormattedAdvisees() const;
};

#endif // ADVISEELISTSERVICE_ACADEMICIAN_H
