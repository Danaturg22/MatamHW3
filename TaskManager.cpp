//
// Created by danat on 1/6/2026.
//
#include "Person.h"
#include "Task.h"
#include "TaskManager.h"
#include "SortedList.h"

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
        for (auto iterator = employeeTasks.begin(); iterator != employeeTasks.end(); iterator++) {
            allTasks.insert(*iterator); //insert every task to the allTasks list
        }
    }
    for (auto iterator = allTasks.begin(); iterator != allTasks.end(); iterator++) {
        std::cout << (*iterator) << std::endl;
    }
}

//note to Dana: check insertions order!!!!!!!!!!!!!!!!!!!!



