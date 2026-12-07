#include <iostream>
#include <iomanip> // i/o manipulation
#include <cstdlib>
#include <ctime>

// Задание: доработать класс Matrix
// 1. В конструкторе заполнить матрицу случайнами значениями
// 2. Написать деструктор
// 3. Добавить int getSize()
// 4. Добавить bool tryGet(int i, int j, int& value) - если индексы корректны, записывает arr[i][j] в value и возвращает true, иначе false.
// 5. Добавить bool trySet(int i, int j, int value) - если индексы корректны, записывает значение и возвращает true, иначе false
// 6. Добавить void fill(int value) - заполнить всю матрицу одним числом.
// 7. Сделать render()
// 8. Добавить void transpose() - транспонирование на месте.
// 9. Добавить метод для подсчета суммы по каждому столбцу (возвращает массив с результатами)
// 10. Добавить метод для подсчета суммы по каждой строке (возвращает массив с результатами)
// 11. Добавить метод,  который подсчитывает сумму главной диагонали
// 12. Добавить метод, который умножает матрицу на число

using namespace std;

class Matrix {
private:
  int size;
  int** arr;

public:
  Matrix(int size) {
    if (size <= 0) {
    this->size = 0;
    arr = nullptr;
    return;
  }

  this->size = size;
  arr = new int*[size];

  for (int i = 0; i < size; i++) {
    arr[i] = new int[size];
  }

  randomize();
  }

  ~Matrix() {
    if (arr == nullptr) {
      return;
    }

    for (int i = 0; i < size; i++) {
      delete[] arr[i];
    }

    delete[] arr;
  }

  void randomize() {
    if (arr == nullptr) {
      return;
    }

    for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
        arr[i][j] = rand() % 100;
      }
    }
  }

  int getSize() const {
    return size;
  }

  bool tryGet(int i, int j, int& value) const {
    if (arr == nullptr || i < 0 || i >= size || j < 0 || j >= size) {
      return false;
    }

    value = arr[i][j];
    return true;
  }

  bool trySet(int i, int j, int value) {
    if (arr == nullptr || i < 0 || i >= size || j < 0 || j >= size) {
      return false;
    }

    arr[i][j] = value;
    return true;
  }

  void fill(int value) {
    if (arr == nullptr) {
      return;
    }

    for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
        arr[i][j] = value;
      }
    }
  }

  int getMax() const {
    if (arr == nullptr) {
      return 0;
    }

    int max = arr[0][0];

    for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
        if (arr[i][j] > max) {
          max = arr[i][j];
        }
      }
    }

    return max;
  }

  void render() const {
    if (arr == nullptr) {
      return;
    }

    // zero-padding width
    int width = to_string(getMax()).length();

    for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
        // zero-padding with zeros to align with the widesst value
        cout << setw(width) << setfill('0') << arr[i][j] << " ";
      }

      cout << endl << endl;
    }
  } 

  void transpose() {
    if (arr == nullptr) {
      return;
    }

    for (int i = 0; i < size; i++) {
      for (int j = i + 1; j < size; j++) {
        swap(arr[i][j], arr[j][i]);
      }
    }
  }

  int* getColumnSums() const {
    if (arr == nullptr) {
      return nullptr;
    }

    int* sums = new int[size] {};

    for (int j = 0; j < size; j++) {
      for (int i = 0; i < size; i++) {
        sums[j] += arr[i][j];
      }
    }

    return sums;
  }

  int* getRowSums() const {
    if (arr == nullptr) {
      return nullptr;
    }

    int* sums = new int[size] {};

    for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
        sums[i] += arr[i][j];
      }
    }

    return sums;
  }

  int getDiagonalSum() const {
    if (arr == nullptr) {
      return 0;
    }

    int sum = 0;

    for (int i = 0; i < size; i++) {
      sum += arr[i][i];
    }

    return sum;
  }

  void multiply(int value) {
    if (arr == nullptr) {
      return;
    }

    for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
        arr[i][j] *= value;
      }
    }
  }
};

void printArray(const int* const arr, int size) {
  if (arr == nullptr || size <= 0) {
    return;
  }

  for (int i = 0; i < size; i++) {
    cout << arr[i] << "; ";
  }

  cout << endl;
}

int main() {
  srand(time(nullptr));

  Matrix matrix(8);

  cout << "Матрица 8x8, инициализированная случайными значениями:" << endl;
  matrix.render();


  cout << "Размер матрицы: " << matrix.getSize() << endl;


  int value;

  if (matrix.tryGet(1, 2, value)) {
    cout << "Элемент [1][2]: " << value << endl;
  }


  matrix.trySet(1, 2, 128);

  cout << endl << "Установка [1][2] в значение 128:" << endl;
  matrix.render();


  matrix.fill(65535);

  cout << "Заполенние матрицы значениями 65535:" << endl;
  matrix.render();


  matrix.randomize();

  cout << "Заполнение матрицы случайными значениями:" << endl;
  matrix.render();

  cout << "Матрица сумы рядов: ";
  int* rowSums = matrix.getRowSums();
  printArray(rowSums, matrix.getSize());
  delete[] rowSums;


  cout << "Матрицы сумы колонн: ";
  int* columnSums = matrix.getColumnSums();
  printArray(columnSums, matrix.getSize());
  delete[] columnSums;


  cout << "Сума главной диагонали: " << matrix.getDiagonalSum() << endl;


  matrix.multiply(2);

  cout << endl << "Умножение на 2:" << endl;
  matrix.render();


  matrix.transpose();

  cout << "Транспозирование:" << endl;
  matrix.render();

  return 0;
}

