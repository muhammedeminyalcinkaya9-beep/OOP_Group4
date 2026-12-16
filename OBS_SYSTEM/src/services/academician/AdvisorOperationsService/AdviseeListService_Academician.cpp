#include "AdviseeListService_Academician.h"

#include <sstream>

namespace {
std::vector<std::string> splitAdviseeListFields(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, '|'))
        fields.push_back(field);
    return fields;
}
}

AdviseeListService_Academician::AdviseeListService_Academician() {
}

AdviseeListService_Academician::~AdviseeListService_Academician() {
}

void AdviseeListService_Academician::parseAdvisees(
    const std::vector<std::string>& lines) {
    adviseeIds.clear();
    adviseeNames.clear();

    for (const std::string& line : lines) {
        if (line.empty() || line[0] == '#')
            continue;

        const std::vector<std::string> fields = splitAdviseeListFields(line);
        if (fields.size() >= 6 && fields[0] == "STUDENT" &&
            fields[5] == academicianId) {
            adviseeIds.push_back(fields[1]);
            adviseeNames.push_back(fields[3]);
        }
    }
}

void AdviseeListService_Academician::loadAdvisees(
    std::string id, DataStorageManager& storage) {
    academicianId = id;
    usersList = storage.getUsersList();
    parseAdvisees(usersList);
}

std::string AdviseeListService_Academician::getFormattedAdvisees() const {
    if (adviseeIds.empty())
        return "Danisman ogrencisi bulunamadi.";

    std::string result;
    for (std::size_t i = 0; i < adviseeIds.size(); ++i) {
        if (i > 0)
            result += '\n';
        result += adviseeNames[i] + " (" + adviseeIds[i] + ")";
    }
    return result;
}
