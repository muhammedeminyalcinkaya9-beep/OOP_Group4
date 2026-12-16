#ifndef USEROPERATIONSSERVICE_ACADEMICIAN_H
#define USEROPERATIONSSERVICE_ACADEMICIAN_H

#include <string>
#include "PasswordChangeService_Academician.h"
#include "TodoListService_Academician.h"
#include "DataStorageManager.h"

// Ana servis (Facade): akademisyenin kullanici islemleri alt servislerini yonetir
class UserOperationsService_Academician {
private:
    PasswordChangeService_Academician passwordChangeService;
    TodoListService_Academician todoListService;

public:
    UserOperationsService_Academician();
    ~UserOperationsService_Academician();

    bool changePassword(std::string academicianId,
                        std::string oldPassword,
                        std::string newPassword,
                        DataStorageManager& storage);

    void addTodoTask(std::string task);
    bool removeTodoTask(int index);
    std::string getTodoList() const;
};

#endif // USEROPERATIONSSERVICE_ACADEMICIAN_H
