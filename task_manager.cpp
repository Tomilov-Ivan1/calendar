#include "calendar.h"
#include <iomanip>
#include <sstream>

bool IsTaskEarlier(const Task& a, const Task& b) {
  if (a.year != b.year) return a.year < b.year;
  if (a.month != b.month) return a.month < b.month;
  if (a.day != b.day) return a.day < b.day;
  if (a.hour != b.hour) return a.hour < b.hour;
  return a.minute < b.minute;
}

void BubbleSortTasks(std::vector<Task>& tasks) {
  int n = tasks.size();
  if (n <= 1) return;
  
  for (int i = 0; i < n - 1; ++i) {
    for (int j = 0; j < n - i - 1; ++j) {
      if (!IsTaskEarlier(tasks[j], tasks[j + 1])) {
        Task temp = tasks[j];
        tasks[j] = tasks[j + 1];
        tasks[j + 1] = temp;
      }
    }
  }
}

void AddTask(std::vector<Task>& tasks) {
  std::cout << std::endl;
  std::cout << "--- ДОБАВЛЕНИЕ НОВОЙ ЗАДАЧИ ---" << std::endl;
  
  Task new_task;
  
  while (true) {
    new_task.year = GetValidatedInt("Введите год (1900-2100): ", 1900, 2100);
    new_task.month = GetValidatedInt("Введите месяц (1-12): ", 1, 12);
    new_task.day = GetValidatedInt("Введите день (1-31): ", 1, 31);
    
    if (IsValidDate(new_task.year, new_task.month, new_task.day)) {
      break;
    }
    std::cout << "Ошибка: некорректная дата. Попробуйте снова." << std::endl;
  }
  
  while (true) {
    new_task.hour = GetValidatedInt("Введите час (0-23): ", 0, 23);
    new_task.minute = GetValidatedInt("Введите минуту (0-59): ", 0, 59);
    
    if (IsValidTime(new_task.hour, new_task.minute)) {
      break;
    }
    std::cout << "Ошибка: некорректное время. Попробуйте снова." << std::endl;
  }
  
  std::cin.ignore(1000, '\n');
  new_task.text = GetValidatedString("Введите текст задачи: ");
  
  // Добавляем задачу в конец
  tasks.push_back(new_task);
  
  // Сортируем весь список
  BubbleSortTasks(tasks);
  
  std::cout << "Задача успешно добавлена!" << std::endl;
  
  int weekday = GetDayOfWeek(new_task.year, new_task.month, new_task.day);
  std::cout << "День недели: " << GetWeekdayName(weekday) << std::endl;
}

void ViewTasks(const std::vector<Task>& tasks) {
  std::cout << std::endl;
  std::cout << "--- СПИСОК ВСЕХ ЗАДАЧ ---" << std::endl;
  
  if (tasks.empty()) {
    std::cout << "Задачи отсутствуют." << std::endl;
    return;
  }
  
  for (size_t i = 0; i < tasks.size(); ++i) {
    const Task& task = tasks[i];
    int weekday = GetDayOfWeek(task.year, task.month, task.day);
    
    std::cout << std::setfill('0');
    std::cout << i + 1 << ". "
              << std::setw(2) << task.day << "."
              << std::setw(2) << task.month << "."
              << task.year << " ("
              << GetWeekdayName(weekday) << ") "
              << std::setw(2) << task.hour << ":"
              << std::setw(2) << task.minute
              << " - " << task.text << std::endl;
    std::cout << std::setfill(' ');
  }
}

void DeleteTask(std::vector<Task>& tasks) {
  ViewTasks(tasks);
  
  if (tasks.empty()) {
    return;
  }
  
  int task_number = GetValidatedInt(
    "Введите номер задачи для удаления (0 для отмены): ", 
    0, 
    static_cast<int>(tasks.size())
  );
  
  if (task_number == 0) {
    std::cout << "Удаление отменено." << std::endl;
    return;
  }
  
  // Удаляем задачу по индексу
  tasks.erase(tasks.begin() + task_number - 1);
  
  std::cout << "Задача успешно удалена!" << std::endl;
}

void EditTask(std::vector<Task>& tasks) {
  ViewTasks(tasks);
  
  if (tasks.empty()) {
    return;
  }
  
  int task_number = GetValidatedInt(
    "Введите номер задачи для редактирования (0 для отмены): ",
    0,
    static_cast<int>(tasks.size())
  );
  
  if (task_number == 0) {
    std::cout << "Редактирование отменено." << std::endl;
    return;
  }
  
  Task& task = tasks[task_number - 1];
  std::cout << std::endl;
  std::cout << "--- РЕДАКТИРОВАНИЕ ЗАДАЧИ ---" << std::endl;
  
  // Сохраняем старую задачу
  Task old_task = task;
  
  while (true) {
    int new_year = GetValidatedInt(
      "Год [" + std::to_string(task.year) + "]: ", 
      1900, 2100
    );
    int new_month = GetValidatedInt(
      "Месяц [" + std::to_string(task.month) + "]: ", 
      1, 12
    );
    int new_day = GetValidatedInt(
      "День [" + std::to_string(task.day) + "]: ", 
      1, 31
    );
    
    if (IsValidDate(new_year, new_month, new_day)) {
      task.year = new_year;
      task.month = new_month;
      task.day = new_day;
      break;
    }
    std::cout << "Ошибка: некорректная дата. Попробуйте снова." << std::endl;
  }
  
  while (true) {
    int new_hour = GetValidatedInt(
      "Час [" + std::to_string(task.hour) + "]: ", 
      0, 23
    );
    int new_minute = GetValidatedInt(
      "Минута [" + std::to_string(task.minute) + "]: ", 
      0, 59
    );
    
    if (IsValidTime(new_hour, new_minute)) {
      task.hour = new_hour;
      task.minute = new_minute;
      break;
    }
    std::cout << "Ошибка: некорректное время. Попробуйте снова." << std::endl;
  }
  
  std::cin.ignore(1000, '\n');
  std::string new_text = GetValidatedString(
    "Текст [" + task.text + "]: "
  );
  if (!new_text.empty()) {
    task.text = new_text;
  }
  
  // Если дата/время изменились, нужно пересортировать
  if (old_task.year != task.year || old_task.month != task.month || 
      old_task.day != task.day || old_task.hour != task.hour || 
      old_task.minute != task.minute) {
    BubbleSortTasks(tasks);
  }
  
  std::cout << "Задача успешно отредактирована!" << std::endl;
}

void SearchTasks(const std::vector<Task>& tasks) {
  std::cout << std::endl;
  std::cout << "--- ПОИСК ЗАДАЧ ПО ДАТЕ ---" << std::endl;
  
  int search_year = GetValidatedInt("Введите год для поиска: ", 1900, 2100);
  int search_month = GetValidatedInt("Введите месяц для поиска: ", 1, 12);
  int search_day = GetValidatedInt("Введите день для поиска: ", 1, 31);
  
  if (!IsValidDate(search_year, search_month, search_day)) {
    std::cout << "Ошибка: некорректная дата для поиска." << std::endl;
    return;
  }
  
  std::cout << std::endl;
  std::cout << "Результаты поиска для "
            << search_day << "." << search_month << "." << search_year
            << ":" << std::endl;
  
  bool found = false;
  int weekday = GetDayOfWeek(search_year, search_month, search_day);
  
  for (size_t i = 0; i < tasks.size(); ++i) {
    const Task& task = tasks[i];
    if (task.year == search_year && 
        task.month == search_month && 
        task.day == search_day) {
      
      std::cout << std::setfill('0');
      std::cout << "• " << std::setw(2) << task.hour << ":"
                << std::setw(2) << task.minute
                << " (" << GetWeekdayName(weekday) << ") - "
                << task.text << std::endl;
      std::cout << std::setfill(' ');
      found = true;
    }
  }
  
  if (!found) {
    std::cout << "Задачи на указанную дату не найдены." << std::endl;
  }
}