// Project2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <iomanip>

using namespace std;

// Базовый абстрактный класс Animal.
// Содержит общие поля (имя, возраст, вес) и чисто виртуальные методы, которые обязаны реализовать производные классы.

class Animal {
protected:
    string name;      // кличка
    int age;          // возраст (лет)
    double weight;    // вес (кг)

public:
    Animal(const string& n, int a, double w)
        : name(n), age(a), weight(w) {}

    // Виртуальный деструктор обязателен при полиморфном удалении
    virtual ~Animal() {}

    // Чисто виртуальные методы — делают класс абстрактным
    virtual void speak() const = 0;          // издаваемый звук
    virtual string getType() const = 0;      // вид животного

    // Обычный (невиртуальный) метод, использующий виртуальные вызовы
    void printInfo() const {
        cout << "=== " << getType() << " по имени " << name << " ===\n";
        cout << "Возраст: " << age << " лет\n";
        cout << "Вес: " << fixed << setprecision(1) << weight << " кг\n";
    }

    // Геттеры
    const string& getName() const { return name; }
    int getAge() const { return age; }
    double getWeight() const { return weight; }
};

// Производный класс Dog.
class Dog : public Animal {
private:
    string breed;     // порода

public:
    Dog(const string& n, int a, double w, const string& b)
        : Animal(n, a, w), breed(b) {}

    void speak() const override {
        cout << name << ": Гав-гав!\n";
    }

    string getType() const override { return "Собака"; }

    // Специфичный метод класса Dog
    void bark() const {
        cout << name << " (" << breed << ") громко лает: ГАВ! ГАВ!\n";
    }

    const string& getBreed() const { return breed; }
};

// Производный класс Cat — кошка.
class Cat : public Animal {
private:
    string color;     // окрас

public:
    Cat(const string& n, int a, double w, const string& c)
        : Animal(n, a, w), color(c) {}

    void speak() const override {
        cout << name << ": Мяу-мяу!\n";
    }

    string getType() const override { return "Кошка"; }

    // Специфичный метод класса Cat
    void meow() const {
        cout << name << " (" << color << " окрас) мурлычет: Мурр-мяу!\n";
    }

    const string& getColor() const { return color; }
};

// Производный класс Bird — птица.
class Bird : public Animal {
private:
    bool canFly;      // умеет ли летать

public:
    Bird(const string& n, int a, double w, bool fly)
        : Animal(n, a, w), canFly(fly) {}

    void speak() const override {
        cout << name << ": Чирик-чирик!\n";
    }

    string getType() const override {
        return canFly ? "Летающая птица" : "Нелетающая птица";
    }

    // Специфичный метод класса Bird
    void fly() const {
        if (canFly) {
            cout << name << " взмахнула крыльями и полетела!\n";
        }
        else {
            cout << name << " не умеет летать, но бодро бегает.\n";
        }
    }

    bool getCanFly() const { return canFly; }
};

// Функция, демонстрирующая полиморфизм.
// Принимает указатель на базовый класс и вызывает виртуальные методы.
void demonstratePolymorphism(const Animal* a) {
    a->printInfo();
    a->speak();          // позднее связывание — вызовется метод производного класса
    cout << "\n";
}

int main() {
    setlocale(LC_ALL, "ru");

    // Создание объектов разных типов
    Dog   dog("Рекс", 5, 32.5, "Немецкая овчарка");
    Cat   cat("Мурка", 3, 4.2, "Рыжий");
    Bird  bird("Кеша", 2, 0.3, true);
    Bird  penguin("Пингвин", 4, 15.0, false);

    // Полиморфное использование через указатели на базовый класс
    cout << "========== ДЕМОНСТРАЦИЯ ПОЛИМОРФИЗМА ==========\n\n";
    vector<Animal*> animals = { &dog, &cat, &bird, &penguin };

    for (Animal* a : animals) {
        demonstratePolymorphism(a);
    }

    // Вызов специфичных методов производных классов
    cout << "========== СПЕЦИФИЧНЫЕ МЕТОДЫ ==========\n\n";
    dog.bark();
    cat.meow();
    bird.fly();
    penguin.fly();

    // Полиморфное удаление через умные указатели (демонстрация виртуального деструктора)
    cout << "\n========== ПОЛИМОРФНОЕ УДАЛЕНИЕ (unique_ptr) ==========\n\n";
    vector<unique_ptr<Animal>> zoo;
    zoo.push_back(make_unique<Dog>("Шарик", 2, 18.0, "Дворняга"));
    zoo.push_back(make_unique<Cat>("Барсик", 1, 3.5, "Серый"));
    zoo.push_back(make_unique<Bird>("Попугай", 3, 0.2, true));

    for (const auto& a : zoo) {
        a->printInfo();
        a->speak();
        cout << "\n";
    }


    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
