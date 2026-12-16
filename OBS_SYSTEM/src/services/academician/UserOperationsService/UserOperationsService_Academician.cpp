#include "UserOperationsService_Academician.h"

UserOperationsService_Academician::UserOperationsService_Academician() {
}

UserOperationsService_Academician::~UserOperationsService_Academician() {
}

bool UserOperationsService_Academician::changePassword(std::string academicianId,
                                                       std::string oldPassword,
                                                       std::string newPassword,
                                                       DataStorageManager& storage) {
    return passwordChangeService.changePassword(
        academicianId, oldPassword, newPassword, storage);
}

void UserOperationsService_Academician::addTodoTask(std::string task) {
    todoListService.addTask(task);
}

bool UserOperationsService_Academician::removeTodoTask(int index) {
    return todoListService.removeTask(index);
}

std::string UserOperationsService_Academician::getTodoList() const {
    return todoListService.getFormattedTodoList();
}
