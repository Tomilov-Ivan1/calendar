#include "calendar.h"
#include <fstream>
#include <sstream>

bool SaveToFile(const std::vector<Task>& tasks, const std::string& filename) {
  std::ofstream file(filename);
  
  if (!file.is_open()) {
    std::cerr << "Ошибка: не удалось открыть файл для записи: " 
              << filename << std::endl;
    return false;
  }
  
  for (size_t i = 0; i < tasks.size(); ++i) {
    const Task& task = tasks[i];
    file << task.year << " " << task.month << " " << task.day << " "
         << task.hour << " " << task.minute << " "
         << task.text << std::endl;
  }
  
  file.close();
  
  if (file.fail()) {
    std::cerr << "Ошибка: произошла ошибка при записи в файл" << std::endl;
    return false;
  }
  
  std::cout << "Задачи успешно сохранены в файл: " << filename << std::endl;
  return true;
}

bool LoadFromFile(std::vector<Task>& tasks, const std::string& filename) {
  std::ifstream file(filename);
  
  if (!file.is_open()) {
    std::cout << "Файл не найден. Будет создан новый файл при сохранении." 
              << std::endl;
    return false;
  }
  
  tasks.clear();
  std::string line;
  int line_number = 0;
  
  while (std::getline(file, line)) {
    ++line_number;
    std::istringstream iss(line);
    Task task;
    
    if (iss >> task.year >> task.month >> task.day 
            >> task.hour >> task.minute) {
      
      std::getline(iss, task.text);
      
      if (!task.text.empty() && task.text[0] == ' ') {
        task.text.erase(0, 1);
      }
      
      if (IsValidDate(task.year, task.month, task.day) && 
          IsValidTime(task.hour, task.minute)) {
        tasks.push_back(task);
      } else {
        std::cerr << "Предупреждение: некорректные данные в строке " 
                  << line_number << " - строка пропущена" << std::endl;
      }
    }
  }
  
  file.close();
  
  // Сортируем загруженные задачи
  BubbleSortTasks(tasks);
  
  if (!tasks.empty()) {
    std::cout << "Загружено " << tasks.size() 
              << " задач из файла: " << filename << std::endl;
  } else {
    std::cout << "Файл загружен, но не содержит корректных задач." << std::endl;
  }
  
  return true;
}