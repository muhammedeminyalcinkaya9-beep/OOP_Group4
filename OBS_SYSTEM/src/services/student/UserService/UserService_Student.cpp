#include "UserService_Student.h"

UserService_Student::UserService_Student() {
}

UserService_Student::~UserService_Student() {
}

bool UserService_Student::changePassword(std::string studentId,
                                         std::string oldPassword,
                                         std::string newPassword,
                                         DataStorageManager& storage) {
    return passwordChangeService.changePassword(
        studentId, oldPassword, newPassword, storage);
}

void UserService_Student::addTodoTask(std::string task) {
    todoListService.addTask(task);
}

bool UserService_Student::removeTodoTask(int index) {
    return todoListService.removeTask(index);
}

std::string UserService_Student::getTodoList() const {
    return todoListService.getFormattedTodoList();
}
