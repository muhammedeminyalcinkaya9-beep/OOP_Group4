#ifndef USERSERVICE_STUDENT_H
#define USERSERVICE_STUDENT_H

#include <string>
#include "PasswordChangeService_Student.h"
#include "TodoListService_Student.h"
#include "DataStorageManager.h"

// Main service (Facade): holds sub-service objects and forwards calls to them
class UserService_Student {
private:
    PasswordChangeService_Student passwordChangeService;
    TodoListService_Student todoListService;

public:
    UserService_Student();
    ~UserService_Student();

    bool changePassword(std::string studentId,
                        std::string oldPassword,
                        std::string newPassword,
                        DataStorageManager& storage);

    void addTodoTask(std::string task);
    bool removeTodoTask(int index);
    std::string getTodoList() const;
};

#endif // USERSERVICE_STUDENT_H
