#include "TaskManager.h"

int main() {
    TaskManager manager("tasks.txt");
    manager.run();
    return 0;
}
