#include <iostream>

// Напишите функцию:
// 
// void applyToArray(int* arr, int count, int (*f)(int));
// Она заменяет каждый элемент массива на f(элемент).
// Продемонстрируйте работу на массиве {1, 2, 3, 4},
// применив к нему square, а затем negate (функции из задачи 1,
// с выводом массива до и после каждого преобразования
// - например, через вспомогательную printArray.
// 
// int a[] = {1, 2, 3, 4};
// applyToArray(a, 4, square);   // a = {1, 4, 9, 16}
// applyToArray(a, 4, negate);   // a = {-1, -4, -9, -16}

#pragma region apply_to_array

void printArray(int* arr, int size) {
  for (int i{}; i < size; i++) {
    std::cout << arr[i] << ' ';
  }

  std::cout << '\n';
}

auto square = [](int x) {return x * x; };
auto negate = [](int x) {return -x; };

void applyToArray(int* arr, int size, int (*func)(int)) {
  for (int i{}; i < size; i++) {
    arr[i] = func(arr[i]);
  }
}

int main() {
  int a[] = {1, 2, 3, 4};

  applyToArray(a, 4, square);
  printArray(a, 4);

  applyToArray(a, 4, negate);
  printArray(a, 4);

  return 0;
}

#pragma endregion
