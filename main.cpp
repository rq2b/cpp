#include <iostream>

#pragma region is_prime

bool is_prime(int number) {
  // Проверить если число является простым
  // Использую guard clauses для читабельности
  
  if (number < 2) {
    return false;
  }
  
  if (number != 2 && number % 2 == 0) {
    return false;
  }
  
  for (int i{3}; i < number; i += 2) {
    if (number % i == 0) {
      return false;
    }
  }
  
  return true;
}

#pragma endregion

#pragma region main

int main() {
  int number{};

  std::cout << "Enter a number: ";
  std::cin >> number;

  bool prime{is_prime(number)};
  std::cout << (prime ? "Prime\n" : "Not prime\n");

  return 0;
}

#pragma endregion

