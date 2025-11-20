#include #include #include #include  
// Базовый класс для ошибок программы class ProgramError : public 
std::exception { protected: std::string message; public: ProgramError(const 
std::string& msg) : message(msg) {} virtual const char* what() const noexcept 
override { return message.c_str(); } virtual ~ProgramError() = default; }; 
// Класс ошибки "недостаточно привилегий" class InsufficientPrivilegesError : 
public ProgramError { public: InsufficientPrivilegesError() : 
ProgramError("Недостаточно привилегий для выполнения операции") {} }; 
// Класс ошибки "ошибка преобразования" class ConversionError : public 
ProgramError { public: ConversionError() : ProgramError("Ошибка 
преобразования данных") {} }; 
// Класс ошибки "невозможно преобразовать значение" class 
ValueConversionError : public ConversionError { public: ValueConversionError() 
: ConversionError() { message = "Невозможно преобразовать значение"; } }; 
// Класс ошибки "невозможно привести к интерфейсу" class InterfaceCastError 
: public ConversionError { public: InterfaceCastError() : ConversionError() { 
message = "Невозможно привести к интерфейсу"; } }; 
// Класс ошибки для выхода за границы массива class IndexOutOfBoundsError 
: public ProgramError { public: IndexOutOfBoundsError(size_t index, size_t size) 
: ProgramError("Индекс " + std::to_string(index) + " выходит за границы 
массива размера " + std::to_string(size)) {} }; 
// Шаблонный класс для хранения массива указателей template class 
PointerArray { private: std::vector<T*> pointers; size_t size; 
public: // Конструктор PointerArray(size_t initialSize = 0) : size(initialSize) { 
pointers.resize(size, nullptr); } 
2 
 
 
3 
 
// Деструктор - освобождаем всю память 
~PointerArray() { 
    clear(); 
} 
 
// Конструктор копирования 
PointerArray(const PointerArray& other) : size(other.size) { 
    pointers.resize(size); 
    for (size_t i = 0; i < size; ++i) { 
        if (other.pointers[i] != nullptr) { 
            pointers[i] = new T(*other.pointers[i]); 
        } else { 
            pointers[i] = nullptr; 
        } 
    } 
} 
 
// Оператор присваивания 
PointerArray& operator=(const PointerArray& other) { 
    if (this != &other) { 
        clear(); 
        size = other.size; 
        pointers.resize(size); 
        for (size_t i = 0; i < size; ++i) { 
            if (other.pointers[i] != nullptr) { 
                pointers[i] = new T(*other.pointers[i]); 
            } else { 
                pointers[i] = nullptr; 
            } 
        } 
    } 
    return *this; 
} 
 
// Перегрузка оператора [] 
T*& operator[](size_t index) { 
    if (index >= size) { 
        throw IndexOutOfBoundsError(index, size); 
 
 
4 
 
    } 
    return pointers[index]; 
} 
 
// Константная версия оператора [] 
const T* operator[](size_t index) const { 
    if (index >= size) { 
        throw IndexOutOfBoundsError(index, size); 
    } 
    return pointers[index]; 
} 
 
// Добавление элемента 
void add(T* ptr, size_t index) { 
    if (index >= size) { 
        // Увеличиваем размер массива если нужно 
        pointers.resize(index + 1, nullptr); 
        size = index + 1; 
    } 
     
    // Удаляем старый объект если он существует 
    if (pointers[index] != nullptr) { 
        delete pointers[index]; 
    } 
    pointers[index] = ptr; 
} 
 
// Получение размера 
size_t getSize() const { 
    return size; 
} 
 
// Очистка массива 
void clear() { 
    for (size_t i = 0; i < size; ++i) { 
        if (pointers[i] != nullptr) { 
            delete pointers[i]; 
            pointers[i] = nullptr; 
        } 
 
 
5 
 
    } 
    pointers.clear(); 
    size = 0; 
} 
 
// Проверка на утечки памяти 
size_t countNonNullPointers() const { 
    size_t count = 0; 
    for (size_t i = 0; i < size; ++i) { 
        if (pointers[i] != nullptr) { 
            count++; 
        } 
    } 
    return count; 
} 
  
}; 
// Тестовый класс 1 - Простая строка class TestString { private: std::string data; 
public: TestString(const std::string& str = "") : data(str) {} 
void setData(const std::string& str) { data = str; } 
std::string getData() const { return data; } 
 
void print() const { 
    std::cout << "TestString: " << data << std::endl; 
} 
  
}; 
// Тестовый класс 2 - Число с операциями class TestNumber { private: int value; 
public: TestNumber(int val = 0) : value(val) {} 
void setValue(int val) { value = val; } 
int getValue() const { return value; } 
 
void doubleValue() { value *= 2; } 
 
void print() const { 
} 
std::cout << "TestNumber: " << value << std::endl; 
}; 
// Тестовый класс 3 - Вектор точек class Point { public: double x, y; 
Point(double x = 0, double y = 0) : x(x), y(y) {} }; 
class TestVector { private: std::vector points; public: void addPoint(double x, 
double y) { points.emplace_back(x, y); } 
void print() const { 
std::cout << "TestVector with " << points.size() << " 
points:" << std::endl; 
for (size_t i = 0; i < points.size(); ++i) { 
std::cout << "  Point " << i << ": (" << points[i].x 
<< ", " << points[i].y << ")" << std::endl; 
} 
} 
}; 
// Функция для демонстрации работы с различными типами template void 
demonstrateArray(const std::string& typeName) { std::cout << "\n=== 
Демонстрация работы с " << typeName << " ===" << std::endl; 
PointerArray<T> array(3); 
// Заполняем массив 
for (size_t i = 0; i < 3; ++i) { 
array.add(new T(), i); 
} 
std::cout << "Размер массива: " << array.getSize() << 
std::endl; 
std::cout << "Ненулевых указателей: " << 
array.countNonNullPointers() << std::endl; 
// Работа с корректными индексами 
6 
 
 
7 
 
try { 
    std::cout << "Обращение к корректным индексам:" << 
std::endl; 
    for (size_t i = 0; i < array.getSize(); ++i) { 
        if (array[i] != nullptr) { 
            array[i]->print(); 
        } 
    } 
} catch (const ProgramError& e) { 
    std::cout << "Ошибка: " << e.what() << std::endl; 
} 
 
// Попытка обращения к несуществующему индексу 
try { 
    std::cout << "Попытка обращения к несуществующему 
индексу 10:" << std::endl; 
    array[10]->print(); 
} catch (const IndexOutOfBoundsError& e) { 
    std::cout << "Поймано исключение: " << e.what() << 
std::endl; 
} 
 
// Автоматическое освобождение памяти при выходе из области 
видимости 
  
} 
// Функция для демонстрации исключений void demonstrateExceptions() { 
std::cout << "\n=== Демонстрация иерархии исключений ===" << std::endl; 
try { 
    throw InsufficientPrivilegesError(); 
} catch (const ProgramError& e) { 
    std::cout << "Поймано исключение: " << e.what() << 
std::endl; 
} 
 
try { 
    throw ValueConversionError(); 
} catch (const ConversionError& e) { 
std::cout << "Поймано исключение: " << e.what() << 
std::endl; 
} 
try { 
throw InterfaceCastError(); 
} catch (const ProgramError& e) { 
std::cout << "Поймано исключение: " << e.what() << 
std::endl; 
} 
} 
// Специализированная демонстрация для TestString void 
demonstrateStringArray() { std::cout << "\n=== Специализированная 
демонстрация для TestString ===" << std::endl; 
PointerArray<TestString> stringArray(2); 
stringArray.add(new TestString("Первая строка"), 0); 
stringArray.add(new TestString("Вторая строка"), 1); 
// Изменение данных через оператор [] 
stringArray[0]->setData("Измененная строка"); 
// Вывод данных 
for (size_t i = 0; i < stringArray.getSize(); ++i) { 
if (stringArray[i] != nullptr) { 
std::cout << "Элемент " << i << ": " << 
stringArray[i]->getData() << std::endl; 
} 
} 
std::cout << "Ненулевых указателей перед очисткой: " << 
stringArray.countNonNullPointers() << std::endl; 
} 
8 
int main() { std::cout << "Программа демонстрации шаблонного класса 
массива указателей и иерархии исключений" << std::endl; 
// Демонстрация иерархии исключений 
demonstrateExceptions(); 
// Демонстрация работы с различными типами 
demonstrateArray<TestString>("TestString"); 
demonstrateArray<TestNumber>("TestNumber");  
demonstrateArray<TestVector>("TestVector"); 
// Специализированная демонстрация 
demonstrateStringArray(); 
// Демонстрация освобождения памяти 
{ 
std::cout << "\n=== Демонстрация освобождения памяти 
===" << std::endl; 
PointerArray<TestNumber> localArray(5); 
for (size_t i = 0; i < 5; ++i) { 
localArray.add(new TestNumber(i * 10), i); 
} 
std::cout << "Создан массив с " << 
localArray.countNonNullPointers() << " объектами" << 
std::endl; 
// Память автоматически освободится при выходе из блока 
} 
std::cout << "Память успешно освобождена" << std::endl; 
// Проверка работы с пустым массивом 
std::cout << "\n=== Проверка с пустым массивом ===" << 
std::endl; 
PointerArray<TestString> emptyArray; 
std::cout << "Размер пустого массива: " << 
emptyArray.getSize() << std::endl; 
// Попытка обращения к пустому массиву 
try { 
emptyArray[0]; 
9 
} catch (const IndexOutOfBoundsError& e) { 
std::cout << "Поймано исключение при обращении к пустому 
массиву: " << e.what() << std::endl; 
} 
std::cout << "\nПрограмма завершена успешно!" << std::endl; 
return 0; 
}