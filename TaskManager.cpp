//
// Created by danat on 1/6/2026.
//
#include "Person.h"
#include "Task.h"
#include "TaskManager.h"
#include "SortedList.h"

TaskManager::~TaskManager() {
    //  for (int i = 0; i < numberOfEmployees; ++i) {
    //      delete &employees[i].getTasks();
    //  }
}


void TaskManager::assignTask(const string& personName, const Task& task) {
    Task taskWithId = task; //copy task to a new Task element with id
    taskWithId.setId(taskIdCounter); //sets id
    taskIdCounter++; //update counter
    for (int i = 0; i < numberOfEmployees; ++i) {
        //check if the person is inside the TaskManger's list of employees
        if (employees[i].getName() == personName) {
            employees[i].assignTask(taskWithId);
            return;
        }
    }
    //if the person is not in the list of employees, check if the list of employees is full
    //if not then add the personName to the array
    if (numberOfEmployees < MAX_PERSONS) {
        //create a tasks sortedlist for the new employee who was just added to the TaskManger
        SortedList<Task> tasks;

        employees[numberOfEmployees] = Person(personName);
        employees[numberOfEmployees].setTasks(tasks);
        employees[numberOfEmployees].assignTask(taskWithId);
        numberOfEmployees++;
        // number of employees is at full
    }
    else {
        throw std::runtime_error("TaskManager is full");
    }
}

void TaskManager::completeTask(const string& personName) {
    for (int i = 0; i < numberOfEmployees; ++i) {
        //check if the person is inside the TaskManger's list of employees
        if (employees[i].getName() == personName) {
            //find the task that is highest property of the person
            //the complete task function will complete Task
            employees[i].completeTask();
        }
    }
}

void TaskManager::bumpPriorityByType(TaskType type, int priority) {
    if (priority < 0) {
        return;
    }

    for (int i = 0; i < numberOfEmployees; ++i) {
        const SortedList<Task>& oldTasks = employees[i].getTasks();

        SortedList<Task> newTasks;

        for (auto iterator = oldTasks.begin(); iterator != oldTasks.end(); ++iterator) {
            Task task = *iterator;

            if (task.getType() == type) {
                int newPriority = task.getPriority() + priority;
                if (newPriority > 100) {
                    //checks if newPriority is in allowed range
                    newPriority = 100;
                }
                Task updatedTask(newPriority, task.getType(), task.getDeacription());
                //new task with updated priority
                updatedTask.setId(task.getId()); //same id
                newTasks.insert(updatedTask);
            }

            else {
                newTasks.insert(task);
            }
        }
        //delete &oldTasks;
        employees[i].setTasks(newTasks);
    }
}


//printAllEmployees runs the employees array, according to the employees amount
//and prints every person using the '<<' operator
void TaskManager::printAllEmployees() const {
    for (int i = 0; i < numberOfEmployees; i++) {
        std::cout << (employees[i]) << std::endl;
    }
}

// printAllTasks will create a SortedList of all tasks, by copying the tasks of every employee
// to a temporary list, run the list using iterators, and insert every task to the allTasks list
// (by 'insert' order) then the function prints all the tasks by order
void TaskManager::printAllTasks() const {
    SortedList<Task> allTasks; // list of all tasks assigned to the employees
    for (int i = 0; i < numberOfEmployees; i++) {
        //list of all the tasks of an employee
        const SortedList<Task>& employeeTasks = employees[i].getTasks();
        for (auto iterator = employeeTasks.begin(); iterator != employeeTasks.end(); ++iterator) {
            allTasks.insert(*iterator); //insert every task to the allTasks list
        }
    }
    for (auto iterator = allTasks.begin(); iterator != allTasks.end(); ++iterator) {
        std::cout << (*iterator) << std::endl;
    }
}


// printTasksByType gets a task type and prints all tasks of this type by priority order
void TaskManager::printTasksByType(TaskType type) const {
    SortedList<Task> tasksOfType; //temporary Sortedlist to save the tasks of the received type
    for (int i = 0; i < numberOfEmployees; i++) {
        //list of all the tasks of an employee
        const SortedList<Task>& employeeTasks = employees[i].getTasks();
        //checks every task
        for (auto iterator = employeeTasks.begin(); iterator != employeeTasks.end(); ++iterator) {
            if ((*iterator).getType() == type) {
                tasksOfType.insert(*iterator); //insert every task of the received type to
            } //the tasksOfType list
        }
    }
    for (auto iterator = tasksOfType.begin(); iterator != tasksOfType.end(); ++iterator) {
        //prints tasks
        std::cout << (*iterator) << std::endl;
    }
}
