#include "AuthenticationLayer.h"
#include <sstream>
#include <vector>

namespace {
std::string trimField(const std::string& s) {
    const std::size_t first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return "";
    const std::size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

std::vector<std::string> splitUserLine(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, '|'))
        fields.push_back(trimField(item));
    return fields;
}
} // namespace

AuthenticationLayer::AuthenticationLayer(DataStorageManager& dtm)
    : dtm(dtm) {
}

AuthenticationLayer::~AuthenticationLayer() {
}

std::unique_ptr<Student> AuthenticationLayer::loginStudent(
    std::string id, std::string password) {

    for (const std::string& line : dtm.getUsersList()) {
        if (line.empty() || line[0] == '#')
            continue;

        const std::vector<std::string> fields = splitUserLine(line);
        if (fields.size() < 3)
            continue;

        const std::string& role = fields[0];
        const std::string& savedId = fields[1];
        const std::string& savedPassword = fields[2];

        if (role == "STUDENT" &&
            savedId == id &&
            savedPassword == password) {

            const std::string fullName = fields.size() > 3 ? fields[3] : "";
            const std::string department = fields.size() > 4 ? fields[4] : "";
            const std::string advisorId = (fields.size() > 5 && fields[5] != "-") ? fields[5] : "";

            return std::make_unique<Student>(
                advisorId, savedId, savedPassword, fullName, department);
        }
    }

    return nullptr;
}

std::unique_ptr<Academician> AuthenticationLayer::loginAcademician(
    std::string id, std::string password) {

    for (const std::string& line : dtm.getUsersList()) {
        if (line.empty() || line[0] == '#')
            continue;

        const std::vector<std::string> fields = splitUserLine(line);
        if (fields.size() < 3)
            continue;

        const std::string& role = fields[0];
        const std::string& savedId = fields[1];
        const std::string& savedPassword = fields[2];

        if (role == "ACADEMICIAN" &&
            savedId == id &&
            savedPassword == password) {

            const std::string fullName = fields.size() > 3 ? fields[3] : "";
            const std::string department = fields.size() > 4 ? fields[4] : "";

            return std::make_unique<Academician>(
                savedId, savedPassword, fullName, department);
        }
    }

    return nullptr;
}
