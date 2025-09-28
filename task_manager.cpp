#include <iostream>
#include <vector>
#include <string>
#include <limits>

// Function to clear input buffer after std::cin
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Function to display the menu
void displayMenu() {
    std::cout << "\n=== Task Manager ===" << std::endl;
    std::cout << "1. Add Task" << std::endl;
    std::cout << "2. View Tasks" << std::endl;
    std::cout << "3. Delete Task" << std::endl;
    std::cout << "4. Exit" << std::endl;
    std::cout << "Enter your choice (1-4): ";
}

// Function to add a task to the vector
void addTask(std::vector<std::string>& tasks) {
    std::string task;
    std::cout << "\nEnter task description: ";
    clearInputBuffer(); // Clear buffer before getline
    std::getline(std::cin, task);
    tasks.push_back(task);
    std::cout << "Task added: \"" << task << "\"" << std::endl;
}

// Function to view all tasks
void viewTasks(const std::vector<std::string>& tasks) {
    if (tasks.empty()) {
        std::cout << "\nNo tasks in the list." << std::endl;
        return;
    }
    std::cout << "\nYour Tasks:" << std::endl;
    for (size_t i = 0; i < tasks.size(); ++i) {
        std::cout << i + 1 << ". " << tasks[i] << std::endl;
    }
}

// Function to delete a task
void deleteTask(std::vector<std::string>& tasks) {
    viewTasks(tasks); // Show tasks first
    if (tasks.empty()) return;

    int index;
    std::cout << "\nEnter task number to delete: ";
    std::cin >> index;

    if (index < 1 || static_cast<size_t>(index) > tasks.size()) {
        std::cout << "Invalid task number!" << std::endl;
        clearInputBuffer();
        return;
    }

    std::string deletedTask = tasks[index - 1];
    tasks.erase(tasks.begin() + (index - 1));
    std::cout << "Task deleted: \"" << deletedTask << "\"" << std::endl;
    clearInputBuffer();
}

int main() {
    std::vector<std::string> tasks; // Store tasks in a vector
    int choice;

    std::cout << "Welcome to the Task Manager App!" << std::endl;

    while (true) {
        displayMenu();
        std::cin >> choice;

        if (std::cin.fail() || choice < 1 || choice > 4) {
            std::cout << "Invalid choice! Please enter 1-4." << std::endl;
            clearInputBuffer();
            continue;
        }

        if (choice == 4) {
            std::cout << "Exiting Task Manager. Goodbye!" << std::endl;
            break;
        }

        switch (choice) {
            case 1:
                addTask(tasks);
                break;
            case 2:
                viewTasks(tasks);
                break;
            case 3:
                deleteTask(tasks);
                break;
        }
    }

    return 0;
}
