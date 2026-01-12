#include "calendar.h"
#include <vector>
#include <string>

int main() {
  std::vector<Task> tasks;
  const std::string filename = "tasks.txt";
  bool program_running = true;
  
  std::cout << "Добро пожаловать в планировщик задач!" << std::endl;
  LoadFromFile(tasks, filename);
  
  while (program_running) {
    ShowMainMenu();
    
    int choice;
    if (!(std::cin >> choice)) {
      std::cout << "Ошибка: пожалуйста, введите число от 0 до 9." << std::endl;
      std::cin.clear();
      std::cin.ignore(1000, '\n');
      continue;
    }
    
    std::cin.ignore(1000, '\n');
    
    switch (choice) {
      case 1: {
        std::cout << std::endl;
        std::cout << "--- ПРОСМОТР КАЛЕНДАРЯ ---" << std::endl;
        int year = GetValidatedInt("Введите год (1900-2100): ", 1900, 2100);
        int month = GetValidatedInt("Введите месяц (1-12): ", 1, 12);
        PrintCalendar(year, month);
        break;
      }
      
      case 2:
        AddTask(tasks);
        break;
      
      case 3:
        ViewTasks(tasks);
        break;
      
      case 4:
        DeleteTask(tasks);
        break;
      
      case 5:
        EditTask(tasks);
        break;
      
      case 6:
        SearchTasks(tasks);
        break;
      
      case 7:
        SaveToFile(tasks, filename);
        break;
      
      case 8:
        LoadFromFile(tasks, filename);
        break;
      
      case 9: {
        std::cout << std::endl;
        std::cout << "--- РАСЧЕТ ДНЯ НЕДЕЛИ ---" << std::endl;
        int year = GetValidatedInt("Введите год (1900-2100): ", 1900, 2100);
        int month = GetValidatedInt("Введите месяц (1-12): ", 1, 12);
        int day = GetValidatedInt("Введите день (1-31): ", 1, 31);
        
        if (IsValidDate(year, month, day)) {
          int weekday = GetDayOfWeek(year, month, day);
          std::cout << day << "." << month << "." << year 
                    << " - это " << GetWeekdayName(weekday) << std::endl;
        } else {
          std::cout << "Ошибка: некорректная дата." << std::endl;
        }
        break;
      }
      
      case 0:
        std::cout << std::endl;
        std::cout << "Сохранение задач перед выходом..." << std::endl;
        SaveToFile(tasks, filename);
        std::cout << "Спасибо за использование планировщика! До свидания!" 
                  << std::endl;
        program_running = false;
        break;
      
      default:
        std::cout << "Ошибка: неверный выбор. Пожалуйста, выберите от 0 до 9." 
                  << std::endl;
        break;
    }
  }
  
  return 0;
}