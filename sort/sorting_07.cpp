#include <iostream>
#include <string>
#include <chrono>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <windows.h>
using namespace std;


// Функция проверки корректности ввода
// Строка должна содержать только цифры и представлять число в диапазоне [10, 1000000].
bool isValidNumber(const string& num)
{
    for (char ch : num)
    {
        if (!(ch >= '0' && ch <= '9'))
        {
            return false;
        }
    }
    int n = stoi(num);
    if (n < 10 || n > 1000000)
    {
        return false;
    }
    return true;
}


// Структура PersonName для хранения полного имени человека (фамилия, имя, отчество)
struct PersonName
{
    string surname = "";
    string name = "";
    string middleName = "";

    // Операторы сравнения для лексикографического сравнения
    bool operator> (const PersonName& other) const
    {
        if (surname != other.surname) return surname > other.surname;
        if (name != other.name) return name > other.name;
        return middleName > other.middleName;
    }
    bool operator< (const PersonName& other) const
    {
        if (surname != other.surname) return surname < other.surname;
        if (name != other.name) return name < other.name;
        return middleName < other.middleName;
    }
    bool operator>= (const PersonName& other) const
    {
        if (surname != other.surname) return surname > other.surname;
        if (name != other.name) return name > other.name;
        return middleName >= other.middleName;
    }
    bool operator<= (const PersonName& other) const
    {
        if (surname != other.surname) return surname < other.surname;
        if (name != other.name) return name < other.name;
        return middleName <= other.middleName;
    }
    bool operator== (const PersonName& other) const
    {
        return (surname == other.surname) && (name == other.name) && (middleName == other.middleName);
    }
};



// Структура Date для хранения даты (день, месяц, год)
struct Date
{
    unsigned short day;
    unsigned short month;
    unsigned short year;

    // Операторы сравнения для дат (сначала по году, месяцу и дню)
    bool operator> (const Date& other) const
    {
        if (year != other.year) return year > other.year;
        if (month != other.month) return month > other.month;
        return day > other.day;
    }
    bool operator< (const Date& other) const
    {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day < other.day;
    }
    bool operator>= (const Date& other) const
    {
        if (year != other.year) return year > other.year;
        if (month != other.month) return month > other.month;
        return day >= other.day;
    }
    bool operator<= (const Date& other) const
    {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day <= other.day;
    }
    bool operator== (const Date& other) const
    {
        return (year == other.year) && (month == other.month) && (day == other.day);
    }
};



// Структура Record для хранения записи с данными:
// - date: дата записи
// - person: ФИО
// - originalLineNumber: номер строки в исходном файле (для проверки стабильности сортировки)
struct Record
{
    Date date;
    PersonName person;
    unsigned int originalLineNumber;  // Исходный номер строки

    // Функция разбора строки вида "28.02.1992 Кузнецов Алексей Дмитриевич"
    void parseFromString(const string& line)
    {
        istringstream iss(line);
        string dateStr;
        iss >> dateStr >> person.surname >> person.name >> person.middleName;

        // Разбор даты в формате "DD.MM.YYYY"
        size_t pos1 = dateStr.find('.');
        size_t pos2 = dateStr.find('.', pos1 + 1);
        date.day = stoi(dateStr.substr(0, pos1));
        date.month = stoi(dateStr.substr(pos1 + 1, pos2 - pos1 - 1));
        date.year = stoi(dateStr.substr(pos2 + 1));
    }

    // Перегрузка оператора вывода для записи данных.
    // Выводится дата, ФИО и оригинальный номер строки.
    friend ostream& operator<<(ostream& out, const Record& rec)
    {
        out << setw(2) << setfill('0') << rec.date.day << "."
            << setw(2) << setfill('0') << rec.date.month << "."
            << rec.date.year << " "
            << rec.person.surname << " "
            << rec.person.name << " "
            << rec.person.middleName
            << " (" << rec.originalLineNumber << ")";
        return out;
    }
};



// Функция для обмена двух записей
void swapRecords(Record& a, Record& b)
{
    Record temp = a;
    a = b;
    b = temp;
}



// Функция для сортировки записей: если даты равны – сравнение идёт по ФИО в обратном порядке
bool recordLess(const Record& a, const Record& b)
{
    if (a.date == b.date)
        return a.person > b.person;  // обратный порядок для ФИО
    return a.date < b.date;
}



// Функция "больше" для записей (используется в пирамидальной сортировке)
bool recordGreater(const Record& a, const Record& b)
{
    return recordLess(b, a);
}



// Функция heapify: поддерживает свойство max-кучи для поддерева с корнем i в массиве записей arr размером n.
void heapify(Record arr[], int n, int i)
{
    int largest = i;           // Изначально считаем, что текущий узел — наибольший
    int left = 2 * i + 1;        // Индекс левого потомка
    int right = 2 * i + 2;       // Индекс правого потомка

    if (left < n && recordGreater(arr[left], arr[largest]))
    {
        largest = left;
    }
    if (right < n&& recordGreater(arr[right], arr[largest]))
    {
        largest = right;
    }
    if (largest != i)
    {
        swapRecords(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}



// Функция пирамидальной сортировки (Heap Sort) "на месте" для массива записей.
void heapSort(Record arr[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, n, i);
    }
    for (int i = n - 1; i > 0; i--) {
        swapRecords(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}



// Функции бинарного поиска, используемые в сортировке вставками.
int binarySearchLeft(int left, int center, const Record& rec, Record* buffer)
{
    while (left < center)
    {
        int middle = left + (center - left) / 2;
        if (rec.date < buffer[middle].date)
        {
            center = middle;
        }
        else if (rec.date > buffer[middle].date)
        {
            left = middle + 1;
        }
        else if (rec.person > buffer[middle].person)
        {
            return middle - 1;
        }
        else
        {
            return middle;
        }
    }
    return left;
}

int binarySearchRight(int center, int right, const Record& rec, Record* buffer)
{
    while (center < right)
    {
        int middle = center + (right - center) / 2;
        if (rec.date < buffer[middle].date)
        {
            right = middle;
        }
        else if (rec.date > buffer[middle].date)
        {
            center = middle + 1;
        }
        else if (rec.person <= buffer[middle].person)
        {
            return middle + 1;
        }
        else
        {
            return middle;
        }
    }
    return center;
}



// Сортировка вставками с использованием бинарного поиска для определения позиции вставки.
Record* insertionSort(const Record* records, unsigned int n)
{
    Record* sortedRecords = new Record[n];
    Record* buffer = new Record[2 * n + 1];

    unsigned int center = n;
    buffer[center] = records[0];
    unsigned int left = center - 1;
    unsigned int right = center + 1;

    for (unsigned int i = 1; i < n; i++)
    {
        Record rec = records[i];
        if ((rec.date < buffer[center].date) || ((rec.date == buffer[center].date) && (rec.person > buffer[center].person)))
        {
            int insertPos;
            if (rec.date < buffer[center].date)
            {
                insertPos = binarySearchLeft(left, center, rec, buffer);
            }
            else
            {
                insertPos = center - 1;
            }
            for (unsigned int j = insertPos; j > left; j--)
            {
                if ((rec.date > buffer[j].date) || ((rec.date == buffer[j].date) && (rec.person <= buffer[j].person)))
                {
                    Record temp = buffer[j];
                    buffer[j] = rec;
                    rec = temp;
                }
            }
            buffer[left] = rec;
            left = left - 1;
        }
        else
        {
            int insertPos;
            if (rec.date > buffer[center].date)
            {
                insertPos = binarySearchRight(center, right, rec, buffer);
            }
            else
            {
                insertPos = center + 1;
            }
            for (unsigned int j = insertPos; j < right; j++)
            {
                if ((rec.date < buffer[j].date) || ((rec.date == buffer[j].date) && (rec.person > buffer[j].person)))
                {
                    Record temp = buffer[j];
                    buffer[j] = rec;
                    rec = temp;
                }
            }
            buffer[right] = rec;
            right = right + 1;
        }
    }
    for (unsigned int i = 0; i < n; i++)
    {
        sortedRecords[i] = buffer[left + i + 1];
    }
    delete[] buffer;
    return sortedRecords;
}



// Функция для заполнения массива записей данными из файла "data.txt".
void fillRecordsFromFile(Record* records, unsigned n)
{
    ifstream in("data.txt");
    string line;
    unsigned int index = 0;
    if (in.is_open())
    {
        while (getline(in, line) && index < n)
        {
            records[index].parseFromString(line);
            records[index].originalLineNumber = index + 1;
            index++;
        }
    }
}



// Функция проверки стабильности сортировки.
// Если для групп с одинаковыми ключами порядок originalLineNumber изменился – сортировка нестабильна.
void checkStability(const Record* records, unsigned int n)
{
    for (unsigned int i = 0; i < n - 1; i++)
    {
        if (!((records[i].date == records[i + 1].date) && (records[i].person == records[i + 1].person)))
        {
            continue;
        }
        for (unsigned int j = i + 1; j < n; j++)
        {
            if (!((records[i].date == records[j].date) && (records[i].person == records[j].person)))
            {
                break;
            }
            if (records[i].originalLineNumber > records[j].originalLineNumber)
            {
                cout << "Сортировка нестабильна:\n";
                cout << records[i] << "\n";
                cout << records[j] << "\n";
                return;
            }
        }
    }
    cout << "Сортировка стабильна\n";
}



// Функция main
int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    string inputStr;
    unsigned int n;

    // Ввод количества записей для обработки (число должно быть в диапазоне [10, 1000000])
    do
    {
        cout << "Введите количество записей: ";
        cin >> inputStr;
        cout << "\n";
    } while (!isValidNumber(inputStr));

    n = stoi(inputStr);

    // Создаем массив исходных записей и заполняем его из файла "data.txt"
    Record* records = new Record[n];
    fillRecordsFromFile(records, n);

    // --- Пирамидальная сортировка (Heap Sort) "на месте" ---
    // Копируем исходный массив в отдельный массив для сортировки
    Record* heapSortedRecords = new Record[n];
    for (unsigned int i = 0; i < n; i++)
    {
        heapSortedRecords[i] = records[i];
    }

    auto start = chrono::steady_clock::now();
    heapSort(heapSortedRecords, n);
    auto end = chrono::steady_clock::now();
    chrono::duration<double> heapTime = end - start;

    ofstream out;
    out.open("heap.txt");
    if (out.is_open())
    {
        for (unsigned int i = 0; i < n; i++)
        {
            out << heapSortedRecords[i] << "\n";
        }
        out << "Время пирамидальной сортировки = " << heapTime.count();
        out.close();
    }

    // --- Сортировка вставками с бинарным поиском ---
    start = chrono::steady_clock::now();
    Record* insertionSortedRecords = insertionSort(records, n);
    end = chrono::steady_clock::now();
    chrono::duration<double> insertionTime = end - start;

    out.open("insert.txt");
    if (out.is_open())
    {
        for (unsigned int i = 0; i < n; i++)
        {
            out << insertionSortedRecords[i] << "\n";
        }
        out << "Время сортировки вставками = " << insertionTime.count();
        out.close();
    }

    // Проверка стабильности сортировки для обоих методов
    cout << "Пирамидальная сортировка:\n";
    checkStability(heapSortedRecords, n);
    cout << "\n";

    cout << "Сортировка вставками:\n";
    checkStability(insertionSortedRecords, n);
    cout << "\n";

    // Освобождаем выделенную память
    delete[] records;
    delete[] heapSortedRecords;
    delete[] insertionSortedRecords;
    return 0;
}
