#ifndef TASK_H
#define TASK_H

#include <string>

class Task {
private:
    int id;
    std::string description;
    bool completed;

public:
    Task(int id, const std::string& desc)
        : id(id), description(desc), completed(false) {}

    int getId() const { return id; }
    std::string getDescription() const { return description; }
    bool isCompleted() const { return completed; }

    void markCompleted() { completed = true; }
};

#endif
