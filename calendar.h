#ifndef CALENDAR_TASK_PLANNER_H_
#define CALENDAR_TASK_PLANNER_H_

#include <iostream>
#include <vector>
#include <string>

struct Task {
  int year;
  int month;
  int day;
  int hour;
  int minute;
  std::string text;
};

// Функции для работы с датами
bool IsLeapYear(int year);
int GetDayOfWeek(int year, int month, int day);
std::string GetWeekdayName(int weekday);
bool IsValidDate(int year, int month, int day);
bool IsValidTime(int hour, int minute);

// Функции для календаря
void PrintCalendar(int year, int month);

// Функции для работы с задачами
void AddTask(std::vector<Task>& tasks);
void ViewTasks(const std::vector<Task>& tasks);
void DeleteTask(std::vector<Task>& tasks);
void EditTask(std::vector<Task>& tasks);
void SearchTasks(const std::vector<Task>& tasks);
bool IsTaskEarlier(const Task& a, const Task& b);
void BubbleSortTasks(std::vector<Task>& tasks);

// Функции для работы с файлами
bool SaveToFile(const std::vector<Task>& tasks, const std::string& filename);
bool LoadFromFile(std::vector<Task>& tasks, const std::string& filename);

// Функции пользовательского интерфейса
void ShowMainMenu();
int GetValidatedInt(const std::string& prompt, int min, int max);
std::string GetValidatedString(const std::string& prompt);

#endif  // CALENDAR_TASK_PLANNER_H_