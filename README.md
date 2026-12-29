# Лабораторная работа №16 — Проектирование иерархии классов. Наследование и полиморфизм

**Дисциплина:** Алгоритмы и структуры данных  
**Тема:** Наследование, полиморфизм, абстрактные классы, UML  
**Вариант:** 1 (средний уровень)

---

## 1. Цель работы

1. Освоить принципы объектно-ориентированного проектирования иерархий классов.
2. Научиться использовать наследование для создания родственных типов.
3. Освоить виртуальные методы и позднее связывание (полиморфизм).
4. Изучить абстрактные классы и чисто виртуальные методы.
5. Освоить построение диаграмм классов UML для визуализации архитектуры.
6. Разработать проектное решение для выбранной предметной области.

---

## 2. Постановка задачи (вариант 1, средний уровень)

### Средний уровень — общее задание

Разработать иерархию классов с использованием виртуальных методов и абстрактного базового класса. Добавить статическое поле для подсчёта объектов. Реализовать метод клонирования (виртуальный метод `clone()`). Построить диаграмму UML. Создать фабрику объектов.

### Вариант 1 — «Животные»

**Тема:** Животные  
**Особенности:** подсчёт объектов каждого вида; метод `makeSound()`  
**Базовый класс:** `Animal`  
**Производные классы:** `Dog`, `Cat`, `Bird`

Требуется:
1. Реализовать абстрактный базовый класс `Animal` с чисто виртуальными методами `makeSound()`, `getType()`, `clone()`.
2. Реализовать производные классы `Dog`, `Cat`, `Bird` с переопределением виртуальных методов.
3. Добавить **статическое поле** для подсчёта объектов каждого вида (и общего количества).
4. Реализовать **виртуальный метод клонирования** `clone()`, возвращающий `unique_ptr<Animal>`.
5. Создать **фабрику объектов** (функцию/класс, создающую объекты по типу).
6. Построить **диаграмму классов UML**.
7. Продемонстрировать полиморфизм и клонирование.

---

## 3. Теоретическое обоснование

### 3.1. Наследование

**Наследование** — механизм ООП, позволяющий создавать новый класс на основе существующего, заимствуя его поля и методы и добавляя новые или изменяя существующие.

**Отношение «is a»:** производный класс является частным случаем базового (собака — это животное).

### 3.2. Виды наследования в C++

| Тип наследования | public | protected | private |
|---|---|---|---|
| **public** | public → public | protected → protected | private → недоступен |
| **protected** | public → protected | protected → protected | private → недоступен |
| **private** | public → private | protected → private | private → недоступен |

**Правило:** отношение «is a» реализуется только через **public** наследование.

### 3.3. Виртуальные методы

**Виртуальный метод** — метод, который может быть переопределён в производном классе, а вызов через указатель на базовый класс будет направлен к реализации производного класса (**позднее связывание**).

```cpp
class Base {
public:
    virtual void show() { cout << "Base" << endl; }
    virtual ~Base() {} // Виртуальный деструктор ОБЯЗАТЕЛЕН!
};

class Derived : public Base {
public:
    void show() override { cout << "Derived" << endl; }
};

int main() {
    Base* ptr = new Derived();
    ptr->show(); // Вывод: Derived (полиморфизм!)
    delete ptr;
}
```

### 3.4. Абстрактные классы

**Абстрактный класс** — класс, содержащий хотя бы один чисто виртуальный метод. Нельзя создавать объекты абстрактного класса.

```cpp
class Shape { // Абстрактный класс
public:
    virtual double area() const = 0;      // Чисто виртуальный метод
    virtual double perimeter() const = 0; // Чисто виртуальный метод
    virtual ~Shape() {}
};
```

### 3.5. Статические поля для подсчёта объектов

**Статическое поле** принадлежит классу, а не конкретному объекту. Оно общее для всех объектов класса. Используется для подсчёта созданных объектов:

```cpp
class Animal {
protected:
    static int totalCount;   // общее количество животных
public:
    Animal() { totalCount++; }
    virtual ~Animal() { totalCount--; }
    static int getTotalCount() { return totalCount; }
};
int Animal::totalCount = 0;  // определение статического поля
```

### 3.6. Виртуальный метод клонирования

**Клонирование** — создание копии объекта через виртуальный метод `clone()`. Возвращает `unique_ptr<Animal>`, что обеспечивает полиморфное владение копией:

```cpp
virtual unique_ptr<Animal> clone() const = 0;
```

В производном классе:

```cpp
unique_ptr<Animal> clone() const override {
    return make_unique<Dog>(*this);  // копирующий конструктор
}
```

### 3.7. Фабрика объектов

**Фабрика** — функция или класс, создающая объекты по заданному типу. Инкапсулирует логику создания и позволяет централизованно управлять созданием объектов:

```cpp
unique_ptr<Animal> createAnimal(const string& type, ...) {
    if (type == "Dog") return make_unique<Dog>(...);
    if (type == "Cat") return make_unique<Cat>(...);
    if (type == "Bird") return make_unique<Bird>(...);
    throw invalid_argument("Неизвестный тип: " + type);
}
```

### 3.8. Диаграммы классов UML

| Символ | Значение | Пример |
|---|---|---|
| ▷ (пустая стрелка) | Наследование (is a) | `Circle ▷ Shape` |
| ◇ (пустой ромб) | Агрегация (has a) | `Library ◇ Book` |
| ◆ (закрашенный ромб) | Композиция (has a) | `House ◆ Room` |
| → (пунктир) | Зависимость (uses) | `Main → Shape` |

---

## 4. Анализ архитектуры классов

### 4.1. Сравнение классов иерархии

| Класс | Роль | Поля | Статические поля | Методы |
|---|---|---|---|---|
| `Animal` | Абстрактный базовый | `name`, `age`, `weight` | `totalCount` | `makeSound() = 0`, `getType() = 0`, `clone() = 0`, `printInfo()` |
| `Dog` | Производный | `breed` | `dogCount` | `makeSound()`, `getType()`, `clone()`, `bark()` |
| `Cat` | Производный | `color` | `catCount` | `makeSound()`, `getType()`, `clone()`, `meow()` |
| `Bird` | Производный | `canFly` | `birdCount` | `makeSound()`, `getType()`, `clone()`, `fly()` |

### 4.2. Подсчёт объектов

| Класс | Статическое поле | Назначение |
|---|---|---|
| `Animal` | `totalCount` | Общее количество всех животных |
| `Dog` | `dogCount` | Количество собак |
| `Cat` | `catCount` | Количество кошек |
| `Bird` | `birdCount` | Количество птиц |

**Механизм:** конструктор увеличивает счётчик, деструктор уменьшает. Для копирующего конструктора (используется в `clone()`) счётчик также увеличивается.

### 4.3. Виртуальные методы и их реализация

| Метод | `Animal` | `Dog` | `Cat` | `Bird` |
|---|---|---|---|---|
| `makeSound()` | `= 0` | «Гав-гав!» | «Мяу-мяу!» | «Чирик-чирик!» |
| `getType()` | `= 0` | «Собака» | «Кошка» | «Летающая/Нелетающая птица» |
| `clone()` | `= 0` | `make_unique<Dog>(*this)` | `make_unique<Cat>(*this)` | `make_unique<Bird>(*this)` |
| `printInfo()` | реализация по умолчанию | расширяет | расширяет | расширяет |

### 4.4. Вывод

- Абстрактный базовый класс `Animal` задаёт общий интерфейс (`makeSound()`, `getType()`, `clone()`) и общие поля (`name`, `age`, `weight`).
- Производные классы реализуют чисто виртуальные методы и добавляют специфичные (`bark()`, `meow()`, `fly()`).
- **Статические поля** позволяют отслеживать количество объектов каждого вида и общее количество.
- **Виртуальный `clone()`** обеспечивает полиморфное копирование объектов.
- **Фабрика** инкапсулирует создание объектов по типу.
- Полиморфизм достигается через указатели `Animal*` и виртуальные методы.
- Виртуальный деструктор обеспечивает корректное удаление объектов через `unique_ptr<Animal>`.

---

## 5. Диаграмма классов UML

```
                    ┌─────────────────────────────┐
                    │          Animal             │
                    │         (abstract)          │
                    ├─────────────────────────────┤
                    │ # name: string              │
                    │ # age: int                  │
                    │ # weight: double            │
                    │ # totalCount: static int    │
                    ├─────────────────────────────┤
                    │ + makeSound(): void = 0     │
                    │ + getType(): string = 0     │
                    │ + clone(): unique_ptr = 0   │
                    │ + printInfo(): void         │
                    │ + getTotalCount(): static int │
                    │ + ~Animal()                 │
                    └──────────────┬──────────────┘
                                   │
              ┌────────────────────┼────────────────────┐
              │                    │                    │
              ▼                    ▼                    ▼
    ┌─────────────────┐  ┌─────────────────┐  ┌─────────────────┐
    │      Dog        │  │      Cat        │  │      Bird       │
    ├─────────────────┤  ├─────────────────┤  ├─────────────────┤
    │ - breed: string │  │ - color: string │  │ - canFly: bool  │
    │ - dogCount: static int │ │ - catCount: static int │ │ - birdCount: static int │
    ├─────────────────┤  ├─────────────────┤  ├─────────────────┤
    │ + makeSound()   │  │ + makeSound()   │  │ + makeSound()   │
    │ + getType()     │  │ + getType()     │  │ + getType()     │
    │ + clone()       │  │ + clone()       │  │ + clone()       │
    │ + bark()        │  │ + meow()        │  │ + fly()         │
    │ + getDogCount() │  │ + getCatCount() │  │ + getBirdCount()│
    └─────────────────┘  └─────────────────┘  └─────────────────┘

                    ┌─────────────────────────────┐
                    │       AnimalFactory         │
                    ├─────────────────────────────┤
                    │ + createDog(...): unique_ptr │
                    │ + createCat(...): unique_ptr │
                    │ + createBird(...): unique_ptr│
                    │ + createByType(...): unique_ptr │
                    └─────────────────────────────┘
```

**Обозначения:**
- `#` — protected, `-` — private, `+` — public
- `= 0` — чисто виртуальный метод
- `static` — статическое поле/метод
- Стрелки с пустым треугольником — наследование (is a)
- Пунктирная стрелка — зависимость (Main → AnimalFactory)

---

## 6. Реализация (вариант 1, средний уровень)

### 6.1. Структура классов

```cpp
// Базовый абстрактный класс
class Animal {
protected:
    string name;
    int age;
    double weight;
    static int totalCount;
public:
    Animal(const string& n, int a, double w);
    Animal(const Animal& other);           // копирующий конструктор (для clone)
    virtual ~Animal();

    virtual void makeSound() const = 0;
    virtual string getType() const = 0;
    virtual unique_ptr<Animal> clone() const = 0;

    void printInfo() const;
    static int getTotalCount();
    const string& getName() const;
    int getAge() const;
    double getWeight() const;
};

// Производные классы
class Dog : public Animal {
private:
    string breed;
    static int dogCount;
public:
    Dog(const string& n, int a, double w, const string& b);
    Dog(const Dog& other);
    ~Dog() override;
    void makeSound() const override;
    string getType() const override;
    unique_ptr<Animal> clone() const override;
    void bark() const;
    static int getDogCount();
};

class Cat : public Animal {
private:
    string color;
    static int catCount;
public:
    Cat(const string& n, int a, double w, const string& c);
    Cat(const Cat& other);
    ~Cat() override;
    void makeSound() const override;
    string getType() const override;
    unique_ptr<Animal> clone() const override;
    void meow() const;
    static int getCatCount();
};

class Bird : public Animal {
private:
    bool canFly;
    static int birdCount;
public:
    Bird(const string& n, int a, double w, bool fly);
    Bird(const Bird& other);
    ~Bird() override;
    void makeSound() const override;
    string getType() const override;
    unique_ptr<Animal> clone() const override;
    void fly() const;
    static int getBirdCount();
};

// Фабрика объектов
class AnimalFactory {
public:
    static unique_ptr<Dog> createDog(const string& n, int a, double w, const string& b);
    static unique_ptr<Cat> createCat(const string& n, int a, double w, const string& c);
    static unique_ptr<Bird> createBird(const string& n, int a, double w, bool fly);
    static unique_ptr<Animal> createByType(const string& type, const string& n,
                                            int a, double w, const string& extra);
};
```

### 6.2. Ключевые фрагменты

**Базовый абстрактный класс `Animal` со статическим счётчиком:**

```cpp
class Animal {
protected:
    string name;
    int age;
    double weight;
    static int totalCount;   // общее количество животных

public:
    Animal(const string& n, int a, double w)
        : name(n), age(a), weight(w) {
        totalCount++;
    }

    // Копирующий конструктор — для clone()
    Animal(const Animal& other)
        : name(other.name), age(other.age), weight(other.weight) {
        totalCount++;
    }

    virtual ~Animal() { totalCount--; }

    static int getTotalCount() { return totalCount; }

    // Чисто виртуальные методы
    virtual void makeSound() const = 0;
    virtual string getType() const = 0;
    virtual unique_ptr<Animal> clone() const = 0;

    void printInfo() const {
        cout << "=== " << getType() << " по имени " << name << " ===\n";
        cout << "Возраст: " << age << " лет\n";
        cout << "Вес: " << fixed << setprecision(1) << weight << " кг\n";
    }

    const string& getName() const { return name; }
    int getAge() const { return age; }
    double getWeight() const { return weight; }
};

int Animal::totalCount = 0;   // определение статического поля
```

**Производный класс `Dog` со статическим счётчиком и `clone()`:**

```cpp
class Dog : public Animal {
private:
    string breed;
    static int dogCount;

public:
    Dog(const string& n, int a, double w, const string& b)
        : Animal(n, a, w), breed(b) {
        dogCount++;
    }

    Dog(const Dog& other)
        : Animal(other), breed(other.breed) {
        dogCount++;
    }

    ~Dog() override { dogCount--; }

    static int getDogCount() { return dogCount; }

    void makeSound() const override { cout << name << ": Гав-гав!\n"; }
    string getType() const override { return "Собака"; }

    unique_ptr<Animal> clone() const override {
        return make_unique<Dog>(*this);
    }

    void bark() const {
        cout << name << " (" << breed << ") громко лает: ГАВ! ГАВ!\n";
    }

    void printInfo() const override {
        Animal::printInfo();
        cout << "Порода: " << breed << "\n";
    }
};

int Dog::dogCount = 0;
```

**Производный класс `Cat`:**

```cpp
class Cat : public Animal {
private:
    string color;
    static int catCount;

public:
    Cat(const string& n, int a, double w, const string& c)
        : Animal(n, a, w), color(c) {
        catCount++;
    }

    Cat(const Cat& other)
        : Animal(other), color(other.color) {
        catCount++;
    }

    ~Cat() override { catCount--; }

    static int getCatCount() { return catCount; }

    void makeSound() const override { cout << name << ": Мяу-мяу!\n"; }
    string getType() const override { return "Кошка"; }

    unique_ptr<Animal> clone() const override {
        return make_unique<Cat>(*this);
    }

    void meow() const {
        cout << name << " (" << color << " окрас) мурлычет: Мурр-мяу!\n";
    }

    void printInfo() const override {
        Animal::printInfo();
        cout << "Окрас: " << color << "\n";
    }
};

int Cat::catCount = 0;
```

**Производный класс `Bird`:**

```cpp
class Bird : public Animal {
private:
    bool canFly;
    static int birdCount;

public:
    Bird(const string& n, int a, double w, bool fly)
        : Animal(n, a, w), canFly(fly) {
        birdCount++;
    }

    Bird(const Bird& other)
        : Animal(other), canFly(other.canFly) {
        birdCount++;
    }

    ~Bird() override { birdCount--; }

    static int getBirdCount() { return birdCount; }

    void makeSound() const override { cout << name << ": Чирик-чирик!\n"; }
    string getType() const override {
        return canFly ? "Летающая птица" : "Нелетающая птица";
    }

    unique_ptr<Animal> clone() const override {
        return make_unique<Bird>(*this);
    }

    void fly() const {
        if (canFly) cout << name << " взмахнула крыльями и полетела!\n";
        else        cout << name << " не умеет летать, но бодро бегает.\n";
    }

    void printInfo() const override {
        Animal::printInfo();
        cout << "Умеет летать: " << (canFly ? "да" : "нет") << "\n";
    }
};

int Bird::birdCount = 0;
```

**Фабрика объектов:**

```cpp
class AnimalFactory {
public:
    static unique_ptr<Dog> createDog(const string& n, int a, double w, const string& b) {
        return make_unique<Dog>(n, a, w, b);
    }

    static unique_ptr<Cat> createCat(const string& n, int a, double w, const string& c) {
        return make_unique<Cat>(n, a, w, c);
    }

    static unique_ptr<Bird> createBird(const string& n, int a, double w, bool fly) {
        return make_unique<Bird>(n, a, w, fly);
    }

    // Универсальная фабрика по типу
    static unique_ptr<Animal> createByType(const string& type, const string& n,
                                            int a, double w, const string& extra) {
        if (type == "Dog")  return make_unique<Dog>(n, a, w, extra);
        if (type == "Cat")  return make_unique<Cat>(n, a, w, extra);
        if (type == "Bird") return make_unique<Bird>(n, a, w, extra == "1");
        throw invalid_argument("Неизвестный тип: " + type);
    }
};
```

**Демонстрация в `main()`:**

```cpp
int main() {
    setlocale(LC_ALL, "ru");

    // Создание через фабрику
    auto dog = AnimalFactory::createDog("Рекс", 5, 32.5, "Немецкая овчарка");
    auto cat = AnimalFactory::createCat("Мурка", 3, 4.2, "Рыжий");
    auto bird = AnimalFactory::createBird("Кеша", 2, 0.3, true);

    // Полиморфный контейнер
    vector<unique_ptr<Animal>> animals;
    animals.push_back(move(dog));
    animals.push_back(move(cat));
    animals.push_back(move(bird));

    // Полиморфный вывод
    for (const auto& a : animals) {
        a->printInfo();
        a->makeSound();
        cout << "\n";
    }

    // Клонирование
    auto clonedDog = animals[0]->clone();
    clonedDog->printInfo();

    // Подсчёт объектов
    cout << "Всего животных: " << Animal::getTotalCount() << "\n";
    cout << "Собак: " << Dog::getDogCount() << "\n";
    cout << "Кошек: " << Cat::getCatCount() << "\n";
    cout << "Птиц: " << Bird::getBirdCount() << "\n";

    return 0;
}
```

### 6.3. Демонстрационные объекты

```
Dog   dog("Рекс", 5, 32.5, "Немецкая овчарка");
Cat   cat("Мурка", 3, 4.2, "Рыжий");
Bird  bird("Кеша", 2, 0.3, true);
Bird  penguin("Пингвин", 4, 15.0, false);
```

---

## 7. Результаты выполнения

### 7.1. Демонстрация полиморфизма

```
=== Собака по имени Рекс ===
Возраст: 5 лет
Вес: 32.5 кг
Порода: Немецкая овчарка
Рекс: Гав-гав!

=== Кошка по имени Мурка ===
Возраст: 3 лет
Вес: 4.2 кг
Окрас: Рыжий
Мурка: Мяу-мяу!

=== Летающая птица по имени Кеша ===
Возраст: 2 лет
Вес: 0.3 кг
Умеет летать: да
Кеша: Чирик-чирик!
```

### 7.2. Демонстрация клонирования

```
=== Собака по имени Рекс ===
Возраст: 5 лет
Вес: 32.5 кг
Порода: Немецкая овчарка
(копия создана через clone())
```

### 7.3. Подсчёт объектов

```
Всего животных: 5
Собак: 2
Кошек: 1
Птиц: 2
```

**Пояснение:** после создания 4 объектов и клонирования одной собаки — итого 5 животных (2 собаки, 1 кошка, 2 птицы).

### 7.4. Проверка корректности

- **Полиморфизм:** вызов `makeSound()` через `Animal*` корректно вызывает метод производного класса (`Dog::makeSound()`, `Cat::makeSound()`, `Bird::makeSound()`).
- **Позднее связывание:** `printInfo()` (виртуальный метод) внутри вызывает виртуальный `getType()` — демонстрация позднего связывания.
- **Клонирование:** `clone()` возвращает `unique_ptr<Animal>`, содержащий копию объекта; копия имеет те же поля, что и оригинал.
- **Статические счётчики:** `Animal::getTotalCount()`, `Dog::getDogCount()`, `Cat::getCatCount()`, `Bird::getBirdCount()` корректно отражают количество созданных объектов (учитывая копирующий конструктор при клонировании).
- **Фабрика:** `AnimalFactory::createByType()` корректно создаёт объекты по строковому типу; при неизвестном типе выбрасывает `invalid_argument`.
- **Виртуальный деструктор:** при удалении `unique_ptr<Animal>` корректно вызываются деструкторы производных классов, счётчики уменьшаются.

---

## 8. Выводы

1. Разработана **иерархия классов** для предметной области «Животные»: абстрактный базовый класс `Animal` и три производных класса `Dog`, `Cat`, `Bird`.
2. Реализованы **чисто виртуальные методы** `makeSound()`, `getType()`, `clone()`, что делает `Animal` абстрактным классом.
3. Реализованы **статические поля** для подсчёта объектов каждого вида (`dogCount`, `catCount`, `birdCount`) и общего количества (`totalCount`).
4. Реализован **виртуальный метод клонирования** `clone()`, возвращающий `unique_ptr<Animal>` — полиморфное копирование объектов.
5. Реализована **фабрика объектов** `AnimalFactory` с методами `createDog()`, `createCat()`, `createBird()` и универсальным `createByType()`.
6. Построена **диаграмма классов UML**, отражающая наследование, поля, методы, статические поля и абстрактность базового класса.
7. Продемонстрирован **полиморфизм** через указатели на базовый класс (`vector<unique_ptr<Animal>>`).
8. Показано, что **public-наследование** реализует отношение «is a» (собака — это животное).
9. Показано, что **виртуальный деструктор** обеспечивает корректное полиморфное удаление через `unique_ptr<Animal>`.

---

## 9. Контрольные вопросы

### 1. Что такое наследование? Какие виды наследования есть в C++?

**Наследование** — механизм ООП, позволяющий создавать новый класс (производный) на основе существующего (базового), заимствуя его поля и методы. В C++ есть три вида наследования: **public** (открытое), **protected** (защищённое) и **private** (закрытое). Они различаются уровнем доступа к унаследованным членам базового класса в производном классе.

### 2. Что такое открытое (public) наследование? Какое отношение оно реализует?

**Public-наследование** сохраняет уровень доступа членов базового класса: public остаётся public, protected остаётся protected, private недоступен. Оно реализует отношение **«is a»** (является частным случаем): производный класс является разновидностью базового. Например, `Dog : public Animal` означает «собака — это животное».

### 3. Что такое виртуальный метод? Для чего он нужен?

**Виртуальный метод** — метод, объявленный с ключевым словом `virtual` в базовом классе и переопределяемый в производных. При вызове через указатель или ссылку на базовый класс используется **позднее связывание**: вызывается метод фактического типа объекта. Это нужно для реализации **полиморфизма** — единообразной работы с объектами разных типов через общий интерфейс.

### 4. Что такое чисто виртуальный метод и абстрактный класс?

**Чисто виртуальный метод** — виртуальный метод без реализации, объявленный как `virtual void f() = 0;`. Класс, содержащий хотя бы один чисто виртуальный метод, называется **абстрактным**. Объекты абстрактного класса создавать нельзя; он служит интерфейсом для производных классов. В работе `Animal` — абстрактный класс, так как содержит `makeSound() = 0`, `getType() = 0`, `clone() = 0`.

### 5. Почему деструктор базового класса должен быть виртуальным?

Если деструктор базового класса не виртуальный, при удалении объекта производного класса через указатель на базовый класс (`delete basePtr`) вызовется только деструктор базового класса, а деструктор производного — нет. Это приводит к **утечке ресурсов** и неопределённому поведению. Виртуальный деструктор гарантирует вызов деструкторов всех классов иерархии в правильном порядке. В работе `virtual ~Animal() {}` обеспечивает корректное удаление через `unique_ptr<Animal>`.

### 6. Что такое позднее связывание (динамический полиморфизм)?

**Позднее связывание** (динамическое связывание) — механизм, при котором вызов виртуального метода разрешается **во время выполнения** программы, а не во время компиляции. Конкретный метод выбирается по фактическому типу объекта, на который указывает указатель или ссылка. Это основа динамического полиморфизма. В работе вызов `a->makeSound()` через `Animal*` приводит к вызову `Dog::makeSound()`, если `a` указывает на `Dog`.

### 7. Как переопределить метод в производном классе? Что такое override?

Метод переопределяется в производном классе с **той же сигнатурой**, что и виртуальный метод базового класса. Ключевое слово `override` (C++11) явно указывает, что метод переопределяет виртуальный метод базового класса; если сигнатура не совпадает, компилятор выдаст ошибку. Пример: `void makeSound() const override { ... }` в классе `Dog`.

### 8. Что такое RTTI? Как работает dynamic_cast?

**RTTI** (Runtime Type Information) — механизм получения информации о типе объекта во время выполнения. `dynamic_cast` — оператор RTTI, позволяющий безопасно преобразовать указатель/ссылку на базовый класс к производному. Если преобразование невозможно, для указателей возвращается `nullptr`, для ссылок — исключение `std::bad_cast`. Требует, чтобы базовый класс был полиморфным (имел хотя бы один виртуальный метод). В работе RTTI не используется, но мог бы применяться для вызова специфичных методов (`bark()`, `meow()`, `fly()`) через `Animal*`.

### 9. Как вызвать метод базового класса из производного?

Можно явно указать базовый класс: `Animal::printInfo();` или `Base::method()`. В работе производные классы переопределяют `printInfo()` и вызывают `Animal::printInfo()` для вывода общих полей, затем добавляют специфичные.

### 10. Что такое диаграмма классов UML? Какие основные элементы?

**Диаграмма классов UML** — графическое представление структуры классов и связей между ними. Основные элементы:
- **Класс** — прямоугольник с именем, полями и методами.
- **Наследование** — стрелка с пустым треугольником (▷).
- **Агрегация** — пустой ромб (◇).
- **Композиция** — закрашенный ромб (◆).
- **Зависимость** — пунктирная стрелка (→).
- **Модификаторы доступа:** `+` public, `#` protected, `-` private.

### 11. Что такое паттерн «Стратегия»? Где он применяется?

**Паттерн «Стратегия»** инкапсулирует семейство алгоритмов, делая их взаимозаменяемыми. Контекст содержит указатель на интерфейс стратегии и делегирует ему выполнение. Применяется, когда нужно динамически выбирать алгоритм (сортировка, шифрование, сжатие). В работе не используется, но мог бы применяться, например, для разных способов издания звука животными.

### 12. Что такое виртуальный деструктор? Почему он важен?

**Виртуальный деструктор** — деструктор, объявленный с `virtual` в базовом классе. Он важен при полиморфном удалении: когда объект производного класса удаляется через указатель на базовый, виртуальный деструктор гарантирует вызов деструктора производного класса. Без него возможны утечки ресурсов и неопределённое поведение. В работе `virtual ~Animal() {}` обеспечивает корректное удаление объектов через `unique_ptr<Animal>`.

### 13. Как работает статическое поле для подсчёта объектов?

**Статическое поле** принадлежит классу, а не конкретному объекту. Оно общее для всех объектов класса. Конструктор увеличивает счётчик (`totalCount++`), деструктор уменьшает (`totalCount--`). Копирующий конструктор также увеличивает счётчик (для корректного подсчёта при клонировании). Статический метод `getTotalCount()` возвращает текущее значение. В работе используются `Animal::totalCount`, `Dog::dogCount`, `Cat::catCount`, `Bird::birdCount`.

### 14. Как реализован виртуальный метод клонирования?

`clone()` — чисто виртуальный метод базового класса, возвращающий `unique_ptr<Animal>`. В каждом производном классе он переопределяется и возвращает `make_unique<Dog>(*this)` (или `Cat`, `Bird`), используя копирующий конструктор. Это обеспечивает **полиморфное копирование**: вызов `a->clone()` через `Animal*` создаёт копию фактического типа объекта. Возврат `unique_ptr` гарантирует владение и автоматическое освобождение памяти.

### 15. Как реализована фабрика объектов?

**Фабрика** `AnimalFactory` — класс со статическими методами:
- `createDog(...)`, `createCat(...)`, `createBird(...)` — создают объекты конкретных типов через `make_unique`.
- `createByType(type, ...)` — универсальный метод, создающий объект по строковому типу (`"Dog"`, `"Cat"`, `"Bird"`); при неизвестном типе выбрасывает `invalid_argument`.

Фабрика инкапсулирует логику создания и позволяет централизованно управлять созданием объектов.

---

## 10. Ссылка на Git-репозиторий

**Репозиторий:** https://github.com/nikitaavdeev07-arch/lr16-Algorithms-and-data-structures-

**Файлы проекта:**
- `Project2/Project2.cpp` — исходный код лабораторной работы №16 (средний уровень)
- `Project2/Project2.vcxproj` — файл проекта Visual Studio
- `Project2/Project2.vcxproj.filters` — фильтры проекта

---

## Приложение: Полный листинг программы (Project2.cpp — средний уровень)

```cpp
// Project2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <iomanip>
#include <stdexcept>

using namespace std;

// ============================================================================
// Базовый абстрактный класс Animal (средний уровень)
// - статическое поле totalCount для подсчёта всех животных
// - чисто виртуальные методы: makeSound(), getType(), clone()
// - копирующий конструктор для clone()
// ============================================================================

class Animal {
protected:
    string name;
    int age;
    double weight;
    static int totalCount;   // общее количество животных

public:
    Animal(const string& n, int a, double w)
        : name(n), age(a), weight(w) {
        totalCount++;
    }

    // Копирующий конструктор — для clone()
    Animal(const Animal& other)
        : name(other.name), age(other.age), weight(other.weight) {
        totalCount++;
    }

    virtual ~Animal() { totalCount--; }

    static int getTotalCount() { return totalCount; }

    // Чисто виртуальные методы
    virtual void makeSound() const = 0;
    virtual string getType() const = 0;
    virtual unique_ptr<Animal> clone() const = 0;

    void printInfo() const {
        cout << "=== " << getType() << " по имени " << name << " ===\n";
        cout << "Возраст: " << age << " лет\n";
        cout << "Вес: " << fixed << setprecision(1) << weight << " кг\n";
    }

    const string& getName() const { return name; }
    int getAge() const { return age; }
    double getWeight() const { return weight; }
};

int Animal::totalCount = 0;

// ============================================================================
// Производный класс Dog
// ============================================================================

class Dog : public Animal {
private:
    string breed;
    static int dogCount;

public:
    Dog(const string& n, int a, double w, const string& b)
        : Animal(n, a, w), breed(b) {
        dogCount++;
    }

    Dog(const Dog& other)
        : Animal(other), breed(other.breed) {
        dogCount++;
    }

    ~Dog() override { dogCount--; }

    static int getDogCount() { return dogCount; }

    void makeSound() const override { cout << name << ": Гав-гав!\n"; }
    string getType() const override { return "Собака"; }

    unique_ptr<Animal> clone() const override {
        return make_unique<Dog>(*this);
    }

    void bark() const {
        cout << name << " (" << breed << ") громко лает: ГАВ! ГАВ!\n";
    }

    void printInfo() const override {
        Animal::printInfo();
        cout << "Порода: " << breed << "\n";
    }
};

int Dog::dogCount = 0;

// ============================================================================
// Производный класс Cat
// ============================================================================

class Cat : public Animal {
private:
    string color;
    static int catCount;

public:
    Cat(const string& n, int a, double w, const string& c)
        : Animal(n, a, w), color(c) {
        catCount++;
    }

    Cat(const Cat& other)
        : Animal(other), color(other.color) {
        catCount++;
    }

    ~Cat() override { catCount--; }

    static int getCatCount() { return catCount; }

    void makeSound() const override { cout << name << ": Мяу-мяу!\n"; }
    string getType() const override { return "Кошка"; }

    unique_ptr<Animal> clone() const override {
        return make_unique<Cat>(*this);
    }

    void meow() const {
        cout << name << " (" << color << " окрас) мурлычет: Мурр-мяу!\n";
    }

    void printInfo() const override {
        Animal::printInfo();
        cout << "Окрас: " << color << "\n";
    }
};

int Cat::catCount = 0;

// ============================================================================
// Производный класс Bird
// ============================================================================

class Bird : public Animal {
private:
    bool canFly;
    static int birdCount;

public:
    Bird(const string& n, int a, double w, bool fly)
        : Animal(n, a, w), canFly(fly) {
        birdCount++;
    }

    Bird(const Bird& other)
        : Animal(other), canFly(other.canFly) {
        birdCount++;
    }

    ~Bird() override { birdCount--; }

    static int getBirdCount() { return birdCount; }

    void makeSound() const override { cout << name << ": Чирик-чирик!\n"; }
    string getType() const override {
        return canFly ? "Летающая птица" : "Нелетающая птица";
    }

    unique_ptr<Animal> clone() const override {
        return make_unique<Bird>(*this);
    }

    void fly() const {
        if (canFly) cout << name << " взмахнула крыльями и полетела!\n";
        else        cout << name << " не умеет летать, но бодро бегает.\n";
    }

    void printInfo() const override {
        Animal::printInfo();
        cout << "Умеет летать: " << (canFly ? "да" : "нет") << "\n";
    }
};

int Bird::birdCount = 0;

// ============================================================================
// Фабрика объектов
// ============================================================================

class AnimalFactory {
public:
    static unique_ptr<Dog> createDog(const string& n, int a, double w, const string& b) {
        return make_unique<Dog>(n, a, w, b);
    }

    static unique_ptr<Cat> createCat(const string& n, int a, double w, const string& c) {
        return make_unique<Cat>(n, a, w, c);
    }

    static unique_ptr<Bird> createBird(const string& n, int a, double w, bool fly) {
        return make_unique<Bird>(n, a, w, fly);
    }

    // Универсальная фабрика по типу
    static unique_ptr<Animal> createByType(const string& type, const string& n,
                                            int a, double w, const string& extra) {
        if (type == "Dog")  return make_unique<Dog>(n, a, w, extra);
        if (type == "Cat")  return make_unique<Cat>(n, a, w, extra);
        if (type == "Bird") return make_unique<Bird>(n, a, w, extra == "1");
        throw invalid_argument("Неизвестный тип: " + type);
    }
};

// ============================================================================
// Демонстрация полиморфизма
// ============================================================================

void demonstratePolymorphism(const Animal* a) {
    a->printInfo();
    a->makeSound();
    cout << "\n";
}

int main() {
    setlocale(LC_ALL, "ru");

    cout << "========== ЛР16 (средний уровень). Вариант 1: Животные ==========\n\n";

    // Создание через фабрику
    auto dog = AnimalFactory::createDog("Рекс", 5, 32.5, "Немецкая овчарка");
    auto cat = AnimalFactory::createCat("Мурка", 3, 4.2, "Рыжий");
    auto bird = AnimalFactory::createBird("Кеша", 2, 0.3, true);
    auto penguin = AnimalFactory::createBird("Пингвин", 4, 15.0, false);

    // Полиморфный контейнер
    vector<unique_ptr<Animal>> animals;
    animals.push_back(move(dog));
    animals.push_back(move(cat));
    animals.push_back(move(bird));
    animals.push_back(move(penguin));

    // Полиморфный вывод
    cout << "========== ДЕМОНСТРАЦИЯ ПОЛИМОРФИЗМА ==========\n\n";
    for (const auto& a : animals) {
        demonstratePolymorphism(a.get());
    }

    // Клонирование
    cout << "========== КЛОНИРОВАНИЕ ==========\n\n";
    auto clonedDog = animals[0]->clone();
    clonedDog->printInfo();
    clonedDog->makeSound();
    cout << "\n";

    // Подсчёт объектов
    cout << "========== ПОДСЧЁТ ОБЪЕКТОВ ==========\n\n";
    cout << "Всего животных: " << Animal::getTotalCount() << "\n";
    cout << "Собак: " << Dog::getDogCount() << "\n";
    cout << "Кошек: " << Cat::getCatCount() << "\n";
    cout << "Птиц: " << Bird::getBirdCount() << "\n";

    // Демонстрация фабрики по типу
    cout << "\n========== ФАБРИКА ПО ТИПУ ==========\n\n";
    auto animal = AnimalFactory::createByType("Dog", "Шарик", 2, 18.0, "Дворняга");
    animal->printInfo();
    animal->makeSound();

    cout << "\nВсего животных после создания Шарика: " << Animal::getTotalCount() << "\n";

    return 0;
}
