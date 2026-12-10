#ifndef TODOLISTSERVICE_ACADEMICIAN_H
#define TODOLISTSERVICE_ACADEMICIAN_H

#include <string>
#include <vector>

class TodoListService_Academician {
private:
    std::vector<std::string> todoItems;

public:
    TodoListService_Academician();
    ~TodoListService_Academician();

    void addTask(std::string task);
    bool removeTask(int index);
    std::string getFormattedTodoList() const;
};

#endif // TODOLISTSERVICE_ACADEMICIAN_H
