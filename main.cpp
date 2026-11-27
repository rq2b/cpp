#include <iostream>
#include <algorithm>

using namespace std;

struct DynamicArray {
  int size;
  int capacity;
  int* data;
};

bool isArrayValid(const DynamicArray* const arr) {
  return arr != nullptr && arr->data != nullptr && arr->size > 0;
}

void sortArray(DynamicArray* const arr) {
  if (!isArrayValid(arr)) {
    return;
  }

  sort(arr->data, arr->data + arr->size);
}

void printArray(const DynamicArray* const arr) {
  if (!isArrayValid(arr)) {
    return;
  }

  for (int i = 0; i < arr->size; i++) {
    cout << arr->data[i] << "; ";
  }

  cout << endl;
}

int main() {
  DynamicArray arr;

  arr.size = 7;
  arr.capacity = 7;
  arr.data = new int[arr.capacity] {16, 4, 2, 32, 128, 8, 64};

  cout << "Source array: ";
  printArray(&arr);

  sortArray(&arr);

  cout << "Sorted array: ";
  printArray(&arr);

  return 0;
}

