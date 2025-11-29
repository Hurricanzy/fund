//Метод разрещения коллизий	- открытая адресация (линейный k > 1)
//Хеш-функция -	середина квадрата
//Таблица - динамическая (статус 0/1/2)

#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <cmath>
#include <algorithm>
#include <cstring>
#include <numeric>
using namespace std;

char** split(const string& s, char delimiter, int& count); // Разделяет строку на подстроки по разделителю
void freeSplitResult(char** arr, int count);

struct Entry
{
    string lastName;   // Фамилия
    string firstName;  // Имя
    string middleName; // Отчество
    string discipline;
    string date;
    int number;
    int fileLine;
    int status;       // Статус записи: 0 - пустой, 1 - занят, 2 - удален

    // Метод для генерации уникального ключа для записи
    string getKey() const
    {
        return lastName + " " + firstName + " " + middleName + " " + to_string(number);
    }

    // Метод для полного сравнения двух записей
    bool isFullMatch(const Entry& other) const
    {
        return lastName == other.lastName &&
               firstName == other.firstName &&
               middleName == other.middleName &&
               discipline == other.discipline &&
               date == other.date &&
               number == other.number;
    }
};

class HashTable
{
private:
    Entry* table;             // Массив для хранения записей
    int capacity;             // Текущая вместимость таблицы
    int size;                 // Текущее количество занятых/логически удаленных элементов
    int initialCapacity;      // Изначальная вместимость таблицы
    int lineCounter;          // Счетчик для присвоения уникального fileLine новым записям
    int k;                    // Шаг линейного пробирования (взаимно простое с capacity)
    const double LOAD_FACTOR = 0.75;  // Коэффициент загрузки для расширения таблицы
    const double SHRINK_FACTOR = 0.25; // Коэффициент загрузки для сжатия таблицы

    // алг Евклида
    int gcd(int a, int b) const
    {
        while (b != 0)
        {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }

    // Поиск взаимно простого числа для k
    int findCoprime(int size) const
    {
        if (size <= 1) return 1;
        for (int k = 2; k < size;  ++k)
        {
            if (gcd(k, size) == 1)
            {
                return k;
            }
        }
        return 1;
    }

    // Метод середины квадратов
    int primaryHash(const string& key) const
    {
        unsigned long hash = 0;
        for (char c : key) {
            hash = hash * 31 + static_cast<unsigned long>(c);
        }
        unsigned long square = hash * hash;

        if (square == 0) return 0;

        int digits = floor(log10(square)) + 1;
        int midStart = digits / 4;
        int midLength = digits / 2;

        if (midLength == 0 && digits > 0) midLength = 1;
        if (midStart + midLength > digits) {
            midLength = digits - midStart;
            if (midLength < 0) midLength = 0;
        }

        if (midStart >= digits || midLength <= 0) {
            return static_cast<int>(square % capacity);
        }

        unsigned long divisorStart = static_cast<unsigned long>(pow(10, midStart));
        unsigned long divisorEnd = static_cast<unsigned long>(pow(10, midLength));

        square /= divisorStart;
        square %= divisorEnd;

        return static_cast<int>(square % capacity);
    }

    // обработка коллизий
    int hash2(const string& key, int attempt) const
    {
        return (primaryHash(key) + attempt * k) % capacity;
    }

    // Поиск слота для ключа
    int findSlot(const string& key, bool findEmpty = false) const
    {
        int firstDeleted = -1;
        for (int i = 0; i < capacity; ++i)
        {
            int index = hash2(key, i);
            if (table[index].status == 0)
            {
                return findEmpty ? (firstDeleted != -1 ? firstDeleted : index) : -1;
            }
            if (table[index].status == 1 && table[index].getKey() == key)
            {
                return index;
            }
            if (table[index].status == 2 && firstDeleted == -1 && findEmpty)
            {
                firstDeleted = index;
            }
        }
        return findEmpty ? firstDeleted : -1;
    }

    // Изменение размера таблицы
    void rehash(int newCapacity)
    {
        Entry* oldTable = table;
        int oldCapacity = capacity;

        table = new Entry[newCapacity];
        for (int i = 0; i < newCapacity; ++i) {
            table[i].status = 0;
            table[i].fileLine = 0;
            table[i].number = 0;
        }

        capacity = newCapacity;
        k = findCoprime(capacity); // Обновляем k для нового размера
        size = 0;

        for (int i = 0; i < oldCapacity; ++i) {
            if (oldTable[i].status == 1) {
                add(oldTable[i], true);
            }
        }

        delete[] oldTable;
    }

public:
    // Конструктор хеш-таблицы
    HashTable(int initialSize) :
            initialCapacity(initialSize),
            capacity(initialSize),
            size(0),
            lineCounter(1)
    {
        table = new Entry[capacity];
        k = findCoprime(capacity); // Инициализируем k
        for (int i = 0; i < capacity; ++i) {
            table[i].status = 0;
        }
    }

    ~HashTable()
    {
        delete[] table;
    }

    // Метод добавления новой записи
    bool add(Entry newEntry, bool isRehash = false)
    {
        if (static_cast<double>(size+1) / capacity >= LOAD_FACTOR && !isRehash)
        {
            rehash(capacity * 2);
        }

        string key = newEntry.getKey();
        int index = findSlot(key, true);

        if (index == -1) return false;
        if (table[index].status == 1 && table[index].getKey() == key) return false;

        if (!isRehash)
        {
            newEntry.fileLine = lineCounter++;
        }

        table[index] = newEntry;
        table[index].status = 1;
        size++;

        return true;
    }

    // Метод удаления записи
    bool remove(const Entry& entryToRemove)
    {
        string key = entryToRemove.getKey();
        int index = findSlot(key);

        if (index == -1 || !table[index].isFullMatch(entryToRemove)) return false;

        table[index].status = 2;
        size--;

        if (capacity > initialCapacity && static_cast<double>(size) / capacity <= SHRINK_FACTOR)
        {
            int newCapacity = max(capacity / 2, initialCapacity);
            rehash(newCapacity);
        }
        return true;
    }

    // Метод поиска элемента
    pair<int, int> search(const string& key) const
    {
        int steps = 0;
        for (int i = 0; i < capacity; ++i)
        {
            int index = hash2(key, i);
            steps++;
            if (table[index].status == 0)
            {
                return {-1, steps};
            }
            if (table[index].status == 1 && table[index].getKey() == key)
            {
                return {table[index].fileLine, steps};
            }
        }
        return {-1, steps};
    }

    // Метод для вывода в файл
    void print(const string& filename) const
    {
        ofstream out(filename);
        for (int i = 0; i < capacity; ++i)
        {
            const auto& entry = table[i];
            out << "Line: " << i
                << " | fileLine: " << entry.fileLine
                << " | Status: " << entry.status;

            if (entry.status != 0)
            {
                out << " | Key: " << entry.getKey()
                    << " | Hash: " << primaryHash(entry.getKey());
            } else {
                out << " | Key: 0"
                    << " | Hash: 0";
            }

            out << " | Discipline: " << entry.discipline
                << " | Date: " << entry.date
                << " | Number: " << entry.number << endl;
        }
        out.close();
    }

    // Метод для вывода в терминал
    void printToConsole() const
    {
        for (int i = 0; i < capacity; ++i)
        {
            const auto& entry = table[i];
            cout << "Line: " << i
                 << " | fileLine: " << entry.fileLine
                 << " | Status: " << entry.status;

            if (entry.status != 0) {
                cout << " | Key: " << entry.getKey()
                     << " | Hash: " << primaryHash(entry.getKey());
            } else {
                cout << " | Key: 0"
                     << " | Hash: 0";
            }

            cout << " | Discipline: " << entry.discipline
                 << " | Date: " << entry.date
                 << " | Number: " << entry.number << endl;
        }
    }

    // Метод для очистки таблицы
    void clear()
    {
        delete[] table;
        capacity = initialCapacity;
        table = new Entry[capacity];
        k = findCoprime(capacity);
        size = 0;
        lineCounter = 1;
        for (int i = 0; i < capacity; ++i) {
            table[i].status = 0;
            table[i].fileLine = 0;
            table[i].number = 0;
        }
    }

    // Метод для вывода текущей вместимости
    void printCapasity()
    {
        cout << " Размерность вашей таблицы = " << capacity << endl;
    }
};

// Функция для разделения строки
char** split(const string& s, char delimiter, int& count)
{
    count = 0;
    for (char c : s) {
        if (c == delimiter) {
            count++;
        }
    }
    count++;

    char** parts = new char*[count];
    int currentPart = 0;
    string currentString;
    stringstream ss(s);

    while (getline(ss, currentString, delimiter)) {
        parts[currentPart] = new char[currentString.length() + 1];
        strcpy(parts[currentPart], currentString.c_str());
        currentPart++;
    }
    return parts;
}

// Функция для освобождения памяти
void freeSplitResult(char** arr, int count)
{
    if (arr) {
        for (int i = 0; i < count; ++i) {
            delete[] arr[i];
        }
        delete[] arr;
    }
}

void printMenu()
{
    cout << "\nГЛАВНОЕ МЕНЮ";
    cout << "\n1. Создать новую хеш-таблицу";
    cout << "\n2. Загрузить данные из файла";
    cout << "\n3. Добавить элемент";
    cout << "\n4. Удалить элемент";
    cout << "\n5. Найти элемент";
    cout << "\n6. Очистить таблицу";
    cout << "\n7. Сохранить таблицу в файл";
    cout << "\n8. Показать размер таблицы";
    cout << "\n9. Показать в терминале";
    cout << "\n0. Выход";
    cout << "\nВыберите действие: ";
}

HashTable* ht = nullptr;

int main()
{
    int choice;
    string filename;
    int initialSize, n;

    do {
        printMenu();
        cin >> choice;

        switch (choice) {
            case 1:
            {
                if (ht) delete ht;
                cout << "   Введите размер таблицы: ";
                cin >> initialSize;
                ht = new HashTable(initialSize);
                cout << "Таблица создана\n";
                break;
            }
            case 2:
            {
                if (!ht) {
                    cout << "Ошибка: сначала создайте таблицу!\n";
                    break;
                }
                cout << "    Сколько строк загрузить? ";
                cin >> n;
                filename = "input2.txt";
                ifstream file(filename);
                if (!file.is_open()) {
                    cout << "Ошибка: файл не найден!\n";
                    break;
                }
                string line;
                int processed = 0;
                cin.ignore();
                while (getline(file, line) && processed < n) {
                    int partsCount = 0;
                    char** parts = split(line, ';', partsCount);
                    if (partsCount != 4) {
                        freeSplitResult(parts, partsCount);
                        continue;
                    }
                    Entry entry;
                    int namePartsCount = 0;
                    char** nameParts = split(parts[0], ' ', namePartsCount);
                    if (namePartsCount != 3) {
                        freeSplitResult(nameParts, namePartsCount);
                        freeSplitResult(parts, partsCount);
                        continue;
                    }
                    entry.lastName = nameParts[0];
                    entry.firstName = nameParts[1];
                    entry.middleName = nameParts[2];
                    entry.discipline = parts[1];
                    entry.date = parts[2];
                    entry.number = stoi(parts[3]);
                    entry.status = 1;
                    if (ht->add(entry)) processed++;
                    freeSplitResult(nameParts, namePartsCount);
                    freeSplitResult(parts, partsCount);
                }
                file.close();
                cout << "Загружено " << processed << " записей\n";
                break;
            }
            case 3:
            {
                if (!ht) {
                    cout << "Ошибка: сначала создайте таблицу!\n";
                    break;
                }
                Entry entry;
                string inputLine;
                cout << "   Введите данные (Ф И О;Дисциплина;Дата(ДД.ММ.ГГГГ);Номер):\n▶ ";
                cin.ignore();
                getline(cin, inputLine);
                int partsCount = 0;
                char** parts = split(inputLine, ';', partsCount);
                if (partsCount != 4) {
                    cout << "Ошибка: Неверный формат ввода. Ожидается 4 части, разделенные точкой с запятой.\n";
                    freeSplitResult(parts, partsCount);
                    break;
                }
                string nameStr = parts[0];
                entry.discipline = parts[1];
                entry.date = parts[2];
                entry.number = stoi(parts[3]);
                int namePartsCount = 0;
                char** nameParts = split(nameStr, ' ', namePartsCount);
                if (namePartsCount != 3) {
                    cout << "✖ Ошибка: ФИО должно состоять из трех частей\n";
                    freeSplitResult(nameParts, namePartsCount);
                    freeSplitResult(parts, partsCount);
                    break;
                }
                entry.lastName = nameParts[0];
                entry.firstName = nameParts[1];
                entry.middleName = nameParts[2];
                entry.status = 1;
                if (ht->add(entry)) cout << "Элемент добавлен\n";
                else cout << "Ошибка: дубликат ключа или невозможно добавить\n";
                freeSplitResult(nameParts, namePartsCount);
                freeSplitResult(parts, partsCount);
                break;
            }
            case 4:
            {
                if (!ht) {
                    cout << "Ошибка: сначала создайте таблицу!\n";
                    break;
                }
                Entry entryToRemove;
                string inputLine;
                cout << "  Введите полные данные для удаления (Ф И О;Дисциплина;Дата(ДД.ММ.ГГГГ);Номер):\n▶ ";
                cin.ignore();
                getline(cin, inputLine);
                int partsCount = 0;
                char** parts = split(inputLine, ';', partsCount);
                if (partsCount != 4) {
                    cout << "Ошибка: Неверный формат ввода. Ожидается 4 части, разделенные точкой с запятой.\n";
                    freeSplitResult(parts, partsCount);
                    break;
                }
                string nameStr = parts[0];
                entryToRemove.discipline = parts[1];
                entryToRemove.date = parts[2];
                entryToRemove.number = stoi(parts[3]);
                int namePartsCount = 0;
                char** nameParts = split(nameStr, ' ', namePartsCount);
                if (namePartsCount != 3) {
                    cout << "Ошибка: ФИО должно состоять из трех частей\n";
                    freeSplitResult(nameParts, namePartsCount);
                    freeSplitResult(parts, partsCount);
                    break;
                }
                entryToRemove.lastName = nameParts[0];
                entryToRemove.firstName = nameParts[1];
                entryToRemove.middleName = nameParts[2];
                if (ht->remove(entryToRemove)) cout << " Элемент удален\n";
                else cout << " Элемент не найден\n";
                freeSplitResult(nameParts, namePartsCount);
                freeSplitResult(parts, partsCount);
                break;
            }
            case 5:
            {
                if (!ht) {
                    cout << " Ошибка: сначала создайте таблицу!\n";
                    break;
                }
                string key;
                cout << "    Введите ключ для поиска (Ф И О Номер): ";
                cin.ignore();
                getline(cin, key);
                auto [foundLine, steps] = ht->search(key);
                cout << (foundLine != -1 ? " Найден в строке: " + to_string(foundLine) : " Не найден")
                     << ", шагов: " << steps << endl;
                break;
            }
            case 6:
            {
                if (!ht) {
                    cout << " Ошибка: сначала создайте таблицу!\n";
                    break;
                }
                ht->clear();
                cout << " Таблица очищена\n";
                break;
            }
            case 7:
            {
                if (!ht) {
                    cout << "Ошибка: сначала создайте таблицу!\n";
                    break;
                }
                ht->print("hash_table_output.txt");
                cout << "Таблица сохранена в файл\n";
                break;
            }
            case 8:
            {
                if (!ht) {
                    cout << " Ошибка: сначала создайте таблицу!\n";
                    break;
                }
                ht->printCapasity();
                break;
            }
            case 9:
            {
                if (!ht) {
                    cout << " Ошибка: сначала создайте таблицу!\n";
                    break;
                }
                cout << "\nСодержимое хеш-таблицы:\n";
                ht->printToConsole();
                break;
            }
            case 0:
                if (ht) delete ht;
                cout << "Выход...\n";
                break;
            default:
                cout << " Неверный выбор!\n";
        }
    } while (choice != 0);

    return 0;
}