#include "calendar.h"

void ShowMainMenu() {
  std::cout << std::endl;
  std::cout << "========================================" << std::endl;
  std::cout << "    КАЛЕНДАРЬ И ПЛАНИРОВЩИК ЗАДАЧ" << std::endl;
  std::cout << "========================================" << std::endl;
  std::cout << "1. Показать календарь месяца" << std::endl;
  std::cout << "2. Добавить новую задачу" << std::endl;
  std::cout << "3. Просмотреть все задачи" << std::endl;
  std::cout << "4. Удалить задачу" << std::endl;
  std::cout << "5. Редактировать задачу" << std::endl;
  std::cout << "6. Поиск задач по дате" << std::endl;
  std::cout << "7. Сохранить задачи в файл" << std::endl;
  std::cout << "8. Загрузить задачи из файла" << std::endl;
  std::cout << "9. Рассчитать день недели для даты" << std::endl;
  std::cout << "0. Выход из программы" << std::endl;
  std::cout << "========================================" << std::endl;
  std::cout << "Выберите действие (0-9): ";
}

int GetValidatedInt(const std::string& prompt, int min, int max) {
  int value;
  bool valid_input = false;
  
  while (!valid_input) {
    std::cout << prompt;
    
    if (!(std::cin >> value)) {
      std::cout << "Ошибка: пожалуйста, введите целое число." << std::endl;
      std::cin.clear();
      std::cin.ignore(1000, '\n');
      continue;
    }
    
    if (value < min || value > max) {
      std::cout << "Ошибка: значение должно быть от " << min 
                << " до " << max << "." << std::endl;
      continue;
    }
    
    valid_input = true;
  }
  
  return value;
}

std::string GetValidatedString(const std::string& prompt) {
  std::string input;
  bool valid_input = false;
  
  while (!valid_input) {
    std::cout << prompt;
    std::getline(std::cin, input);
    
    size_t start = input.find_first_not_of(" \t\n\r");
    size_t end = input.find_last_not_of(" \t\n\r");
    
    if (start == std::string::npos) {
      input = "";
    } else {
      input = input.substr(start, end - start + 1);
    }
    
    if (input.empty()) {
      std::cout << "Ошибка: поле не может быть пустым. Попробуйте снова." 
                << std::endl;
      continue;
    }
    
    valid_input = true;
  }
  
  return input;
}