#ifndef USERSERVICE_ACADEMICIAN_H
#define USERSERVICE_ACADEMICIAN_H

#include <string>
#include "PasswordChangeService_Academician.h"
#include "TodoListService_Academician.h"
#include "DataStorageManager.h"

// Ana servis (Facade): sadece alt servis nesnelerini tutar ve cagrilari onlara yonlendirir
class UserService_Academician {
private:
    PasswordChangeService_Academician passwordChangeService;
    TodoListService_Academician todoListService;

public:
    UserService_Academician();
    ~UserService_Academician();

    bool changePassword(std::string academicianId,
                        std::string oldPassword,
                        std::string newPassword,
                        DataStorageManager& storage);

    void addTodoTask(std::string task);
    bool removeTodoTask(int index);
    std::string getTodoList() const;
};

#endif // USERSERVICE_ACADEMICIAN_H
