#include <iostream> 
#include <vector> 
#include <string> 
#include <memory> 
using namespace std; 
// базовый класс - деталь 
class detail { 
protected: 
string name; // название детали 
double weight; // вес детали 
// защищенный конструктор - запрещает прямое создание 
detail(string n, double w) : name(n), weight(w) {} 
public: 
// виртуальный деструктор для корректного удаления 
virtual ~detail() = default; 
// виртуальный метод показа информации 
virtual void show() const { 
2 
cout << "деталь: " << name << ", вес: " << weight << " кг" << endl; 
} 
// объявление дружественной шаблонной функции 
template<typename type, typename... args> 
friend type* create(args... arguments); 
}; 
// производный класс - сборка 
class assembly : public detail { 
private: 
vector<detail*> parts; // вектор для хранения компонентов сборки 
protected: 
// защищенный конструктор сборки 
assembly(string n, double w) : detail(n, w) {} 
public: 
// метод добавления детали в сборку 
void addpart(detail* part) { 
parts.push_back(part); 
} 
// переопределенный метод показа информации 
void show() const override { 
cout << "сборка: " << name << endl; 
3 
cout << "  составные части:" << endl; 
for (const auto& part : parts) { 
cout << "    "; 
part->show(); 
} 
} 
// объявление дружественной функции в производном классе 
template<typename type, typename... args> 
friend type* create(args... arguments); 
}; 
// шаблонная функция для создания объектов 
template<typename type, typename... args> 
type* create(args... arguments) { 
return new type(arguments...); 
} 
int main() { 
vector<detail*> storage; 
// создаем детали 
detail* bolt = create<detail>("болт", 0.3); 
detail* nut = create<detail>("гайка", 0.07); 
detail* gear1 = create<detail>("шестерня", 0.9); 
detail* gear2 = create<detail>("шестерня", 0.7); 
4 
// создаем сборки 
assembly* engine = create<assembly>("двигатель", 11.0); 
assembly* mechanism = create<assembly>("механизм", 8.0); 
// добавляем детали в сборки 
engine->addpart(bolt); 
engine->addpart(gear1); 
mechanism->addpart(nut); 
mechanism->addpart(gear2); 
// сохраняем все объекты 
storage.insert(storage.end(), {bolt, nut, gear1, gear2, engine, mechanism}); 
// выводим информацию 
cout << "=== ИНФОРМАЦИЯ О ДЕТАЛЯХ И СБОРКАХ ===" << endl; 
for (const auto& item : storage) { 
item->show(); 
cout << endl; 
} 
// освобождаем память 
for (auto item : storage) { 
delete item; 
} 
5 
return 0; 
}