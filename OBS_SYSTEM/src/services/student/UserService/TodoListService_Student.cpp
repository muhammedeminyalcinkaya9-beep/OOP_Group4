#include "TodoListService_Student.h"

TodoListService_Student::TodoListService_Student() {
}

TodoListService_Student::~TodoListService_Student() {
}

void TodoListService_Student::addTask(std::string task) {
    if (!task.empty())
        todoItems.push_back(task);
}

bool TodoListService_Student::removeTask(int index) {
    if (index < 0 || static_cast<std::size_t>(index) >= todoItems.size())
        return false;

    todoItems.erase(todoItems.begin() + index);
    return true;
}

std::string TodoListService_Student::getFormattedTodoList() const {
    if (todoItems.empty())
        return "Yapilacak gorev yok.";

    std::string result;
    for (std::size_t i = 0; i < todoItems.size(); ++i) {
        if (i > 0)
            result += '\n';
        result += std::to_string(i + 1) + ". " + todoItems[i];
    }
    return result;
}
