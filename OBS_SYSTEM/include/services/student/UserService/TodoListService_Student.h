#ifndef TODOLISTSERVICE_STUDENT_H
#define TODOLISTSERVICE_STUDENT_H

#include <string>
#include <vector>

// burayı yapmayız belki no need gibi
class TodoListService_Student {
private:
    std::vector<std::string> todoItems;

public:
    TodoListService_Student();
    ~TodoListService_Student();

    void addTask(std::string task);
    bool removeTask(int index);
    std::string getFormattedTodoList() const;
};

#endif // TODOLISTSERVICE_STUDENT_H
