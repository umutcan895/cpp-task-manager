#include "TaskManager.h"
#include <iostream>
#include <fstream>
#include <limits>

using namespace std;

TaskManager::TaskManager(const string& file)
    : filename(file), nextId(1) {}


void TaskManager::load() {
    ifstream in(filename);
    if (!in.is_open()) return;

    tasks.clear();
    nextId = 1;

    string line;
    while (getline(in, line)) {
        if (!line.empty()) {
            tasks.emplace_back(nextId++, line);
        }
    }
}


void TaskManager::saveTasks() const {
    ofstream out(filename);
    for (const auto& task : tasks) {
        out << task.getDescription() << "\n";
    }
}


void TaskManager::addTask() {
    string desc;
    cout << "Enter task description: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, desc);

    if (desc.empty()) {
        cout << "Task cannot be empty.\n";
        return;
    }

    tasks.emplace_back(nextId++, desc);
    saveTasks();
    cout << "Task added.\n";
}


void TaskManager::viewTasks() const {
    if (tasks.empty()) {
        cout << "No tasks yet.\n";
        return;
    }

    cout << "Tasks:\n";
    for (const auto& task : tasks) {
        cout << task.getId() << ". "
             << task.getDescription()
             << (task.isCompleted() ? " [DONE]" : "")
             << "\n";
    }
}


void TaskManager::deleteTask(int taskId) {
    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
        if (it->getId() == taskId) {
            tasks.erase(it);
            saveTasks();
            cout << "Task deleted.\n";
            return;
        }
    }
    cout << "Task not found.\n";
}

void TaskManager::run() {
    load();

    while (true) {
        cout << "\nMenu:\n";
        cout << "1 - Add task\n";
        cout << "2 - View tasks\n";
        cout << "3 - Delete task\n";
        cout << "0 - Exit\n";
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addTask();
                break;
            case 2:
                viewTasks();
                break;
            case 3: {
                if (tasks.empty()) {
                    cout << "No tasks to delete.\n";
                    break;
                }
                cout << "Enter task ID to delete: ";
                int num;
                cin >> num;

                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Please enter a number.\n";
                    break;
                }

                deleteTask(num);
                break;
            }
            case 0:
                saveTasks();
                cout << "Exiting...\n";
                return;
            default:
                cout << "Invalid choice.\n";
        }
    }
}
