#include <iostream>

// Сделать калькулятор стоимости поездки на авто.
// Входные данные: расстояние в км, расход топлива на 100 км, стоимость 1л топлива.

#pragma region trip_price

float calculate_trip_price(float distance_km, float fuel_per_100km, float fuel_price) {
  return (distance_km * 0.01 * fuel_per_100km) * fuel_price;
}

int main() {
  float distance_km{ 16.0 };
  float fuel_per_100_km{ 30.0 };
  float fuel_price{ 80.0 };

  float trip_price = calculate_trip_price(distance_km, fuel_per_100_km, fuel_price);

  std::cout << "Стоимость поездки: " << trip_price << "грн" << '\n';
  return 0;
}

#pragma endregion
