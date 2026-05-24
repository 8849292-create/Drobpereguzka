// Drobpereguzka.cpp : 
//

#include <iostream>
#include <clocale>
#include <fstream>
#include <string>
#include <Windows.h> // Для корректного отображения кириллицы
using namespace std;
///////////////////////////////////////

class Drob
{
private:
    int chislitel;   //
    int znamenatel;  //
    static int count;  // статическая 

public:

    // Конструктор по умолчанию делегирует конструктору с параметрами
    Drob() : Drob(0, 1) {}

    // конструктор с параметрами
    Drob(int ch, int zn) {
        chislitel = ch;
        if (zn == 0) {
            cout << " Ошибка, деление на ноль!\n";
            znamenatel = 1;
        }
        else {
            znamenatel = zn;
        }
        count++;    // увеличиваем сетчик при создании объекта
    }
    // методы сохр. и загр.
    void saveToFile(const string& filename) const;
    void loadFromFile(const string& filename);


    // деструктор
    ~Drob() {
        count--;
    }

    // функция ввода 
    void inputDrob() {
        char slach;
        cout << " Введите дробь в формате а/в: \n";
        cin >> chislitel >> slach >> znamenatel;

        if (znamenatel == 0) {
            cout << " Ошибка! Деление на ноль" << endl;
            chislitel = 0;
            znamenatel = 1;
            cout << endl;
        }
    }
    // функция вывода на экран
    void showDisplay() const {
        cout << chislitel << "/" << znamenatel << endl;
    }
    // Перегрузка оператора +
    Drob operator+(const Drob& other) const {
        Drob result;
        result.chislitel = chislitel * other.znamenatel + other.chislitel * znamenatel;
        result.znamenatel = znamenatel * other.znamenatel;
        return result;
    }
    
    //Перегрузка оператора -
    Drob operator-(const Drob& other) const {
        Drob result;
        result.chislitel = chislitel * other.znamenatel - other.chislitel * znamenatel;
        result.znamenatel = znamenatel * other.znamenatel;
        return result;
    }
    // Перегрузка оператора *
    Drob operator*(const Drob& other) const {
        Drob result;
        result.chislitel = chislitel * other.chislitel;
        result.znamenatel = znamenatel * other.znamenatel;
        return result;
    }
    // Перегрузка оператора / (деление)
    Drob operator/(const Drob& other) const {
        Drob result;
        // проверка на ноль
        if (other.chislitel == 0) {
            cout << "Ошибка, деление на ноль: ";
            result.znamenatel = 1;
            result.chislitel = 0;  // возвращаем нулевую дробь
        }
        result.chislitel = chislitel * other.znamenatel;
        result.znamenatel = znamenatel * other.chislitel;
        return result;
    }

    // статическая функция
    static int getCount() {
        return count;
    }    
};

// Инициализация статической переменной
int Drob::count = 0;

//методы сохр. и загрузки
void Drob::saveToFile(const string& filename) const {
    ofstream fout(filename, ios::app);

    fout << "---------------------------------\n";
    fout << "Дробь:\n";
    fout << chislitel << " / "<< znamenatel << "\n";
    fout << "---------------------------------\n";

    fout.close();
}
 
void Drob::loadFromFile(const string& filename) {
    ifstream fin(filename);
        
    fin >> chislitel;       
    fin >> znamenatel;      

    if (znamenatel == 0) {
        cout << "Ошибка! знаменатель = 0\n";
        znamenatel = 1;
    }

    fin.close();
}


int main()
{
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);     // кодировка ввода (CP1251)
    SetConsoleOutputCP(1251);   // кодировка вывода (CP1251)

    cout << " Начальное количество объектов: " << Drob::getCount() << "\n";

    Drob f1, f2, sum, diff, mult, del;

    cout << " После создания 6 объектов: " << Drob::getCount() << "\n";
    cout << endl;

    // Вводим дроби с клавиатуры
    cout << " Первая дробь: " << endl;
    f1.inputDrob();

    cout << " Вторая дробь: " << endl;
    f2.inputDrob();
    cout << "-----------------------------------";
    cout << "\n Дробь 1: ";
    f1.showDisplay();

    cout << " Дробь 2: ";
    f2.showDisplay();
    //-------------------------
    cout << "-----------------------------------";
    cout << "\nВыполнение арифметической операции\n";
    cout << "-----------------------------------";
    cout << "\n Сложение (f1 + f2): ";
    sum = f1 + f2;
    sum.showDisplay();

    //--------------------------
    cout << " Вычитание  (f1 - f2): ";
    diff = f1 - f2;
    diff.showDisplay();

    //-------------------------
    cout << " Умножение  (f1 * f2): ";
    mult = f1 * f2;
    mult.showDisplay();

    //--------------------
    cout << " Деление (f1 / f2): ";
    del = f1 / f2;
    del.showDisplay();
    cout << endl;

    cout << " Остаток объектов перед выходом: " << Drob::getCount() << "\n";
    cout << " Адресс - 1: " << &Drob::getCount << "\n";
    cout << "-----------------------------------\n";
    //---------------------------------------
    // сохраняем дробь
    f1.saveToFile("drob.txt");

    // созд. новый объект для загрузки
    Drob dLoad;

    dLoad.loadFromFile("drob.txt");

    cout << "\nЗагруженная дробь: ";
    dLoad.showDisplay();

    return 0;
}


