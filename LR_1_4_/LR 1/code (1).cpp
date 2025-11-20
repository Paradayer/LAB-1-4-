#include <iostream>
using namespace std;

int main() {
    int n;
    
    cout << "Введите размер массива: ";
    cin >> n;
    
    // проверка размера
    if (n <= 0) {
        cout << "Ошибка! Размер должен быть больше 0" << endl;
        return 0;
    }
    
    // Создаем массив
    int* arr = new int[n];
    
    cout << "Введите " << n << " чисел:" << endl;
    
    // Заполняем массив
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    cout << endl << "Адрес начала массива: " << arr << endl;
    
    // Выводим информацию о элементах
    for (int i = 0; i < n; i++) {
        // Считаем расстояние от начала
        long distance = (long)(&arr[i]) - (long)arr;
        
        cout << "Индекс: " << i << ", Значение: " << arr[i] 
             << ", Адрес: " << &arr[i] << ", Расстояние: " << distance << " байт" << endl;
    }
    
    // Освобождаем память
    delete[] arr;
    
    return 0;
}
