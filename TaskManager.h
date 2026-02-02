#ifndef TASKMANAGER_H
#define TASKMANAGER_H


#include "Task.h"
#include <vector>
#include <string>

class TaskManager {
private:
std::vector<Task> tasks;
int nextId;

    std::string filename;

public:
    TaskManager(const std::string& file);

    void run();

private:
    void load();
    void saveTasks() const;
    void addTask();
    void viewTasks() const;
    void deleteTask(int taskNum);
};

#endif
