#include <iostream>

#pragma region circle_equation

void circle_equation() {
  // Окружность на плоскости
  // Пользователь вводит координаты центра круга, радиус круга и координаты точки
  // Программа делает вывод по принадлежности точки Окружности
  
  int x{};
  int y{};
  int radius{};

  std::cout << "Check whether a point belongs to a circle\n";

  std::cout << "Enter the circle's center X coordinate: ";
  std::cin >> x;

  std::cout << "Enter the circle's center Y coordinate: ";
  std::cin >> y;

  std::cout << "Enter the circle's radius: ";
  std::cin >> radius;

  int point_x{};
  int point_y{};

  std::cout << "Enter the point's X coordinate: ";
  std::cin >> point_x;

  std::cout << "Enter the point's Y coordinate: ";
  std::cin >> point_y;
  
  int leg_a{ point_x - x };
  int leg_b{ point_y - y };

  int distance_squared { leg_a * leg_a + leg_b * leg_b };
  int radius_squared { radius * radius };

  if (distance_squared <= radius_squared) {
    std::cout << "The point belongs to the circle\n";
  } else {
    std::cout << "The point does not belong to the circle\n";
  }
}

#pragma endregion

#pragma region main

int main() {
  circle_equation();
  return 0;
}

#pragma endregion

