#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <limits>
#include <chrono>
#include <clocale>
using namespace std;
using namespace chrono;


struct Records
{
    string fio;
    string subject;
    string date;
    int NumberRequest; //номер запроса
    int initline; //номер строки в инпуте

    Records() {}
    Records(string fio, string subject, string date, int num, int line)
    {
        this->fio = fio;
        this->subject = subject;
        this->date = date;
        this->NumberRequest = num;
        this->initline = line;
    }
};

struct Info
{
    int index;
    int steps;
};


void heapify(Records arr[], int n, int i)
{
    int largest = i; //наибольший элемент = корень
    int l = 2 * i + 1; //левый потомок
    int r = 2 * i + 2;

    if (l < n && arr[l].NumberRequest > arr[largest].NumberRequest)
        largest = l;

    if (r < n && arr[r].NumberRequest > arr[largest].NumberRequest)
        largest = r;

    if (largest != i)
    {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}


void heapSort(Records arr[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i >= 0; i--)
    {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}



// Линейный поиск с конца
Info linear_search(Records a[], int key, int n)
{
    Info result = {-1, 0};
    for (int i = n - 1; i >= 0; i--)
    {
        result.steps++;
        if (a[i].NumberRequest == key)
        {
            result.index = i;
            break;
        }
    }
    return result;
}


// Интерполяционный поиск
Info interpolation_search(Records a[], int key, int n)
{
    int low = 0, high = n - 1, steps = 0, result = -1;

    while (low <= high && key >= a[low].NumberRequest && key <= a[high].NumberRequest)
    {
        steps++;

        if (a[high].NumberRequest == a[low].NumberRequest)
            break;

        int pos = low + ((double)(key - a[low].NumberRequest) * (high - low)) / (a[high].NumberRequest - a[low].NumberRequest);

        if (pos < 0 || pos >= n)
            break;

        if (a[pos].NumberRequest == key)
        {
            result = pos;

            while (pos + 1 < n && a[pos + 1].NumberRequest == key)
            {
                pos++;
                steps++;
                result = pos;
            }
            break;
        }

        if (a[pos].NumberRequest < key)
            low = pos + 1;
        else
            high = pos - 1;
    }

    return {result, steps};
}


//разделения строки
string* splitstring(string text, char delimiter = ';')
{
    int count = 1;
    for (char c : text)
    {
        if (c == delimiter) count++;
    }

    string* arr = new string[count];
    size_t begin = 0, end = text.find(delimiter);
    int index = 0;

    while (end != string::npos)
    {
        arr[index++] = text.substr(begin, end - begin);
        begin = end + 1;
        end = text.find(delimiter, begin);
    }
    arr[index] = text.substr(begin);

    return arr;
}


//чтение первых N строк
Records* readFirstNLines(const string& filename, int n)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "Ошибка открытия файла: " << filename << endl;
        return nullptr;
    }

    Records* lines = new Records[n];
    string line;
    int count = 0;

    while (count < n && getline(file, line))
    {
        string* temp = splitstring(line); // Разделяем строку
        lines[count] = Records(temp[0], temp[1], temp[2], stoi(temp[3]), count);
        delete[] temp;
        count++;
    }

    file.close();
    return lines;
}


int main()
{
    setlocale(LC_ALL, "ru");

    auto start = high_resolution_clock::now();

    string inputfile = "input3.txt";
    int n;

    do
    {
        cout << "Введите число N (10 < N <= 1000000): ";
        if (!(cin >> n))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Неверный ввод. Повторите попытку.\n";
            n = 0;
            continue;
        }
    } while (n <= 10 || n > 1000000);

    cout << "Введите ключ: ";
    int key;
    cin >> key;

    Records* records = readFirstNLines(inputfile, n);
    if (!records) return 1;


    heapSort(records, n);


    Info lin = linear_search(records, key, n);
    cout << "\nЛинейный поиск:\n";
    if (lin.index != -1)
    {
        cout << "Номер строки в файле: " << records[lin.index].initline + 1 << endl;
        cout << "Количество шагов: " << lin.steps << endl;
    } else
    {
        cout << "Элемент не найден\n";
    }


    // Выполнение интерполяционного поиска
    Info interp = interpolation_search(records, key, n);
    cout << "\nИнтерполяционный поиск:\n";
    if (interp.index != -1)
    {
        cout << "Номер строки в файле: " << records[interp.index].initline + 1 << endl;
        cout << "Количество шагов: " << interp.steps << endl;
    } else
    {
        cout << "Элемент не найден\n";
    }


    auto end = high_resolution_clock::now();
    duration<double> duration = end - start;
    cout << "\nВремя выполнения программы: " << duration.count() << " секунд\n";

    delete[] records;
    return 0;
}
