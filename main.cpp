#include <iostream>

const int MIN_RAND = -100;
const int MAX_RAND = 50;

template <typename T,  const size_t SIZE>
void PrintArr(const T (&arr)[SIZE]) {
    for (size_t i = 0; i < SIZE; i++)
        std::cout << arr[i] << " | ";

    std::cout << std::endl;
}

template <typename T, const size_t SIZE>
void FillArr(T (&arr)[SIZE]) {
    for (size_t i = 0; i < SIZE; i++)
        arr[i] = rand() % (MAX_RAND - MIN_RAND + 1) + MIN_RAND;
    PrintArr(arr);
}
template <typename T, const size_t SIZE>
void SortArr(T (&arr)[SIZE]) {
    for (size_t i = 0; i < SIZE; i++) {
        for (size_t j = SIZE - 1; j > i; j--) {
            if (arr[j] < arr[j - 1])
                std::swap(arr[j], arr[j - 1]);
        }
    }
    PrintArr(arr);
}
template <typename T, const size_t SIZE>
void SortArrInDescending(T (&arr)[SIZE]) {
    for (size_t i = 0; i < SIZE; i++) {
        for (size_t j = SIZE - 1; j > i; j--) {
            if (arr[j] > arr[j - 1])
                std::swap(arr[j], arr[j - 1]);
        }
    }
    PrintArr(arr);
}
template <typename T, const size_t SIZE>
int FindMaxOddIndex(T (&arr)[SIZE]) {
    int max_odd_value = 0;
    int max_odd_index = -1;
    for (int i = 0; i < SIZE; i++) {
        if (arr[i] % 2 != 0 && arr[i] > max_odd_value) {
            max_odd_value = arr[i];
            max_odd_index = i;
        }
    }
    if (max_odd_index == -1) {
        std::cerr << "No odd values in array\n";
        return -1;
    }
    else return max_odd_index;
}

template <typename T, const size_t SIZE>
void LeftShift(T (&arr)[SIZE], int start_index, int end_index) {
    if (start_index >= end_index) {
        std::cerr << "Invalid range to shift\n";
        return;
    }

    int last_value_index = arr[start_index];
    for (int i = start_index; i < end_index; i++) arr[i] = arr[i + 1];

    arr[end_index] = last_value_index;
}

template <typename T, const size_t SIZE>
void RightShift(T (&arr)[SIZE], int start_index, int end_index) {
    if (start_index >= end_index) {
        std::cerr << "Invalid range to shift\n";
        return;
    }

    int first_value_index = arr[end_index];
    for (int i = end_index; i > start_index; i--)  arr[i] = arr[i - 1];

    arr[start_index] = first_value_index;
}

template <typename T, const size_t SIZE>
void ShiftArray(T (&arr)[SIZE]) {
    const int RIGHT_SHIFT_COUNT = 3;
    int max_odd_index = FindMaxOddIndex(arr);
    std::cout << "Max odd value: " << arr[max_odd_index] << std::endl;

    if (max_odd_index == -1) {
        std::cerr << "No odd values in array\n";
        return;
    }
    if (max_odd_index < SIZE - 1) {
        for (int shift_count = 1; shift_count <= RIGHT_SHIFT_COUNT; shift_count++)
            LeftShift(arr, max_odd_index + 1, SIZE - 1);
        std::cout << "Array after shifting elements to right of the max odd: \n";
        PrintArr(arr);
    }
    else {
        std::cerr << "No values to shift right of the max odd value\n";
        return;
    }

    if (max_odd_index > 0) {
        RightShift(arr, 0, max_odd_index - 1);
        std::cout << "Array after shifting elements to left of the max odd: \n";
        PrintArr(arr);
    }
    else {
        std::cerr << "No values to shift left of the max odd value\n";
        return;
    }

    std::cout << "Array after shifting: \n";
    PrintArr(arr);
}

template <typename T, const size_t SIZE>
void SumBetweenZeros(T (&arr)[SIZE]) {
    int first_zero_index = -1;
    int second_zero_index = -1;
    int sum_between_zeros = 0;

    for (int i = 0; i < SIZE; i++) {
        if (arr[i] == 0) {
            if (first_zero_index == -1)
                first_zero_index = i;
            else {
                second_zero_index = i;
                break;
            }
        }
    }
    if (second_zero_index == -1) {
        std::cerr << "Not enough zeros to calculate\n";
        return;
    }
    for (int i = first_zero_index + 1; i < second_zero_index; i++)
        sum_between_zeros += arr[i];

    std::cout << "Sum between zeros on position [" << first_zero_index
    << "] and [" << second_zero_index << "] is " << sum_between_zeros << std::endl;
}

int main() {
    // 1. Введите одномерный целочисленный массив. Найдите наибольший нечетный элемент. Далее
    // трижды осуществите циклический сдвиг влево элементов, стоящих справа от найденного
    // максимума, и один раз сдвиг элементов вправо, стоящих слева от найденного максимума.
    const int SIZE = 20;
    int arr[SIZE];
    FillArr(arr);
    ShiftArray(arr);
    SortArr(arr);
    SortArrInDescending(arr);

    // 2. Найдите сумму элементов массива между двумя первыми нулями. Если двух нулей нет в
    // массиве, то выведите ноль.
    // const int SIZE = 10;
    // int arr[SIZE];
    // FillArr(arr);
    // SumBetweenZeros(arr);

    return 0;
}