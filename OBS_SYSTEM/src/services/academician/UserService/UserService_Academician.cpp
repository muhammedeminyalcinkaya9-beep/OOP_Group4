#include "UserService_Academician.h"

UserService_Academician::UserService_Academician() {
}

UserService_Academician::~UserService_Academician() {
}

bool UserService_Academician::changePassword(std::string academicianId,
                                             std::string oldPassword,
                                             std::string newPassword,
                                             DataStorageManager& storage) {
    return passwordChangeService.changePassword(
        academicianId, oldPassword, newPassword, storage);
}

void UserService_Academician::addTodoTask(std::string task) {
    todoListService.addTask(task);
}

bool UserService_Academician::removeTodoTask(int index) {
    return todoListService.removeTask(index);
}

std::string UserService_Academician::getTodoList() const {
    return todoListService.getFormattedTodoList();
}
