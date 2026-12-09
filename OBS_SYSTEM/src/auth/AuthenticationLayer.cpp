#include "AuthenticationLayer.h"

AuthenticationLayer::AuthenticationLayer(DataStorageManager& dtm)
    : dtm(dtm) {
}

AuthenticationLayer::~AuthenticationLayer() {
}

// GECICI: Her turlu giris basarili (sifre yanlis olsa bile). Dogrulama sonra eklenecek.
std::unique_ptr<Student> AuthenticationLayer::loginStudent(std::string id, std::string password) {
    return std::make_unique<Student>("", id, password, "", "");
}

// GECICI: Her turlu giris basarili (sifre yanlis olsa bile). Dogrulama sonra eklenecek.
std::unique_ptr<Academician> AuthenticationLayer::loginAcademician(std::string id, std::string password) {
    return std::make_unique<Academician>(id, password, "", "");
}
