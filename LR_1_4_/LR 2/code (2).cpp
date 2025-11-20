#include <iostream>
#include <string>
using namespace std;

class Publication {
protected:
    string name;
    float price;
public:
    void getdata() {
        cout << "Введите название: ";
        cin >> name;
        cout << "Введите цену: ";
        cin >> price;
    }
    
    void putdata() {
        cout << "Название: " << name << endl;
        cout << "Цена: " << price << endl;
    }
};

class Book : public Publication {
private:
    int pages;
public:
    void getdata() {
        Publication::getdata();
        cout << "Введите количество страниц: ";
        cin >> pages;
    }
    
    void putdata() {
        Publication::putdata();
        cout << "Страниц: " << pages << endl;
    }
};

class Type : public Publication {
private:
    float time;
public:
    void getdata() {
        Publication::getdata();
        cout << "Введите время записи (минуты): ";
        cin >> time;
    }
    
    void putdata() {
        Publication::putdata();
        cout << "Время записи: " << time << " минут" << endl;
    }
};

int main() {
    Book book1;
    Type type1;
    
    cout << "=== Ввод данных о книге ===" << endl;
    book1.getdata();
    
    cout << "\n=== Ввод данных о записи ===" << endl;
    type1.getdata();
    
    cout << "\n=== Информация о книге ===" << endl;
    book1.putdata();
    
    cout << "\n=== Информация о записи ===" << endl;
    type1.putdata();
    
    return 0;
}
