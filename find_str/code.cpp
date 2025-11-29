#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
using namespace std;
using namespace std::chrono;


// Функция поиска по алгоритму Бойера–Мура–Хорспула
bool BMH(const string& pattern, const string& text, int requiredCount, const int* shift)
{
    int m = pattern.length();
    int n = text.length();
    int foundCount = 0;   // Счётчик найденных вхождений

    if (m == 0 || m > n) return false;

    int i = 0;
    while (i <= n - m)
    {
        int j = m - 1; //начинаем сравнение с конца шаблона
        while (j >= 0 && pattern[j] == text[i + j])
            j--;
        if (j < 0)
        {
            foundCount++;
            if (foundCount > requiredCount) return false;
            i += m; //сдвигаем на длину шаблона
        }
        else
        {
            //сдвиг по таблице при несовпадении
            i += shift[(unsigned char)text[i + m - 1]];
        }
    }
    return foundCount == requiredCount;
}

// Построение префикс-функции для KMP
int* pre_kmp(const string& pattern)
{
    int size = pattern.size();
    int* pi = new int[size];  //массив префикс-функции
    pi[0] = 0;
    int j = 0;    //индекс предыдущего префикса

    for (int i = 1; i < size; i++)
    {
        while (j > 0 && pattern[j] != pattern[i])
            j = pi[j - 1];
        if (pattern[j] == pattern[i])
            j++;
        pi[i] = j;
    }
    return pi;
}

// Функция поиска по алгоритму Кнута-Морриса-Пратта
bool kmp(const string& text, const string& pattern, int requiredCount, const int* pi)
{
    if (pattern.empty()) return false;

    int j = 0;  //индекс в шаблоне
    int m = pattern.length();
    int foundCount = 0;

    for (size_t i = 0; i < text.length(); i++)
    {
        while (j > 0 && pattern[j] != text[i])
            j = pi[j - 1];
        if (pattern[j] == text[i])
            j++;
        if (j == m)
        {
            foundCount++;
            if (foundCount > requiredCount)
                return false;
            j = pi[j - 1];
        }
    }
    return foundCount == requiredCount;
}

// Считывает первые n строк из файла
string* readFirstNLines(const string& filename, int n)
{
    ifstream file(filename);
    if (!file.is_open()) return nullptr;

    string* lines = new string[n];
    int lineCount = 0;
    while (lineCount < n && getline(file, lines[lineCount]))
        lineCount++;
    file.close();
    return lines;
}


// Делит строку на три части по символу-разделителю
string* splitFields(const string& text, char delim = ';')
{
    string* fields = new string[3];

    size_t pos1 = text.find(delim);
    size_t pos2 = text.find(delim, pos1 + 1);

    // Извлекаем подстроки
    fields[0] = text.substr(0, pos1);
    fields[1] = text.substr(pos1 + 1, pos2 - pos1 - 1);
    fields[2] = text.substr(pos2 + 1);
    return fields;
}

// Записывает результат
void writeResults(const string& filename, string* results, int count, double time)
{
    ofstream out(filename);
    for (int i = 0; i < count; i++)
        out << results[i] << endl;
    out << "Search time: " << time << " seconds" << endl;
    out.close();
}


int main()
{
    string input = "input.txt";
    string output1 = "output_BMH.txt";
    string output2 = "output_KMP.txt";

    int n;
    cout << "number of lines: ";
    cin >> n;

    string* lines = readFirstNLines(input, n);
    if (!lines)
    {
        cerr << "Error opening input file" << endl;
        return 1;
    }


    /////////////////////////////////////////////////////////////
    string patterns[3] = {"Golubev", "Bio", "20"};
    int counts[3] = {1, 1, 2};
//////////////////////////////////////////////////////////

    //таблица сдвигов для каждого шаблона
    int shiftTable[3][256];
    for (int k = 0; k < 3; k++)
    {
        int m = patterns[k].length();
        for (int i = 0; i < 256; i++)
            shiftTable[k][i] = m;
        for (int i = 0; i < m - 1; i++)
            shiftTable[k][(unsigned char)patterns[k][i]] = m - i - 1;
    }

    // Префикс-функции для каждого шаблона
    int* piTable[3];
    for (int k = 0; k < 3; k++)
        piTable[k] = pre_kmp(patterns[k]);


    string* bmhResults = new string[n];
    string* kmpResults = new string[n];
    int bmhCount = 0, kmpCount = 0;

    //поиск BMH
    auto start1 = high_resolution_clock::now();
    for (int i = 0; i < n; i++)
    {
        string* fields = splitFields(lines[i]);
        bool allMatch = true;
        for (int j = 0; j < 3; j++)
        {
            if (!BMH(patterns[j], fields[j], counts[j], shiftTable[j]))
            {
                allMatch = false;
                break;
            }
        }
        if (allMatch)
            bmhResults[bmhCount++] = to_string(i + 1) + ": " + lines[i];
        delete[] fields;
    }
    auto end1 = high_resolution_clock::now();



    //поиск KMP
    auto start2 = high_resolution_clock::now();
    for (int i = 0; i < n; i++)
    {
        string* fields = splitFields(lines[i]);
        bool allMatch = true;
        for (int j = 0; j < 3; j++)
        {
            if (!kmp(fields[j], patterns[j], counts[j], piTable[j]))
            {
                allMatch = false;
                break;
            }
        }
        if (allMatch)
            kmpResults[kmpCount++] = to_string(i + 1) + ": " + lines[i];
        delete[] fields;
    }
    auto end2 = high_resolution_clock::now();


    writeResults(output1, bmhResults, bmhCount, duration<double>(end1 - start1).count());
    writeResults(output2, kmpResults, kmpCount, duration<double>(end2 - start2).count());

    delete[] lines;
    delete[] bmhResults;
    delete[] kmpResults;
    for (int i = 0; i < 3; i++)
        delete[] piTable[i];
    return 0;
}
