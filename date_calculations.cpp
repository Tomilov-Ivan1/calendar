#include "calendar.h"
#include <iomanip>

bool IsLeapYear(int year) {
  return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int GetDayOfWeek(int year, int month, int day) {
  if (month < 3) {
    month += 12;
    year--;
  }
  int q = day;
  int m = month;
  int K = year % 100;
  int J = year / 100;
  int h = (q + (13 * (m + 1)) / 5 + K + K / 4 + J / 4 + 5 * J) % 7;
  return (h + 6) % 7; 
}
std::string GetWeekdayName(int weekday) {
  const std::string days[] = {
    "Воскресенье", "Понедельник", "Вторник", "Среда", 
    "Четверг", "Пятница", "Суббота"
  };
  if (weekday >= 0 && weekday < 7) {
    return days[weekday];
  }
  return "Неизвестный день";
}

bool IsValidDate(int year, int month, int day) {
  if (year < 1900 || year > 2100) return false;
  if (month < 1 || month > 12) return false;
  
  const int days_in_month[] = {
    31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
  };
  
  int max_days = days_in_month[month - 1];
  if (month == 2 && IsLeapYear(year)) {
    max_days = 29;
  }
  
  return (day >= 1 && day <= max_days);
}

bool IsValidTime(int hour, int minute) {
  return (hour >= 0 && hour <= 23) && (minute >= 0 && minute <= 59);
}

void PrintCalendar(int year, int month) {
  if (!IsValidDate(year, month, 1)) {
    std::cout << "Ошибка: некорректная дата" << std::endl;
    return;
  }
  
  const std::string months[] = {
    "Январь", "Февраль", "Март", "Апрель", "Май", "Июнь",
    "Июль", "Август", "Сентябрь", "Октябрь", "Ноябрь", "Декабрь"
  };
  
  const int days_in_month[] = {
    31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
  };
  
  int max_days = days_in_month[month - 1];
  if (month == 2 && IsLeapYear(year)) {
    max_days = 29;
  }
  
  std::cout << std::endl;
  std::cout << "=== " << months[month - 1] << " " << year << " ===" << std::endl;
  std::cout << "Пн Вт Ср Чт Пт Сб Вс" << std::endl;
  
  int first_day = GetDayOfWeek(year, month, 1);
  first_day = (first_day + 6) % 7;
  
  for (int i = 0; i < first_day; ++i) {
    std::cout << "   ";
  }
  
  for (int day = 1; day <= max_days; ++day) {
    std::cout << std::setw(2) << day << " ";
    if ((first_day + day) % 7 == 0) {
      std::cout << std::endl;
    }
  }
  
  std::cout << std::endl;
  std::cout << "====================" << std::endl;
}