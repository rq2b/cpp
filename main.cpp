#include <iostream>

// заполнить массив из 10 элементов целочисленными значениями.
// Найти максимальное, минимальное значение и сумму элементов

#pragma region min_max_and_sum

int main() {
  // девять элементов, десятый - дефолтный: 0
  int arr[10]{ 3, 3, 3, 3, 3, 3, 3, 3, 6 };

  int min{};
  int max{};
  int sum{};

  for (int i{}; i < 10; i++) {
    if (arr[i] < min) {
      min = arr[i];
      continue;
    }

    if (arr[i] > max) {
      max = arr[i];
      continue;
    }

    sum += arr[i];
  }

  std::cout << "Минимальное значение: " << min << '\n';
  std::cout << "Максимальное значение: " << max << '\n';
  std::cout << "Сума элементов: " << sum << '\n';

  return 0;
}

#pragma endregion
