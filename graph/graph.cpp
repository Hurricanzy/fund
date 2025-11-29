//Обход	- в глубину (нерекурсивная реализация)
//Алгоритмы работы с графом - остов (Краскала)
//Граф	- неориентированный, взвешенный
//Представление графа	- матрица смежности
//Кратчайший путь - Нет


#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <stack>
#include <limits>
#include <algorithm>
using namespace std;


class Graph
{
private:
    int size;          // количество вершин
    int** adjMatrix;   // Матрица смежности для хранения весов рёбер
    string* vertices;  // Массив имен вершин

    // числа в буквенное обозначение вершины (1 -> A, 2 -> B, ..., 27 -> AA)
    string numberToLetters(int n)
    {
        string result;
        while (n > 0)
        {
            int remainder = (n - 1) % 26;
            result = char('A' + remainder) + result;
            n = (n - 1) / 26;
        }
        return result;
    }

    // Инициализация пустого графа заданного размера
    void initEmptyGraph(int n)
    {
        size = n;
        adjMatrix = new int*[size];
        vertices = new string[size];

        for (int i = 0; i < size; i++)
        {
            adjMatrix[i] = new int[size];
            for (int j = 0; j < size; j++)
            {
                // 0 для петель, inf для отсутствующих рёбер
                adjMatrix[i][j] = (i == j) ? 0 : numeric_limits<int>::max();
            }
            vertices[i] = numberToLetters(i + 1);
        }
    }


    // Чтение графа из файла
    bool readFromFile(const string& filename)
    {
        ifstream inputFile(filename);
        if (!inputFile)
        {
            return false;
        }

        inputFile >> size;
        if (!inputFile || size < 5 || size > 100)
        {
            inputFile.close();
            return false;
        }
        adjMatrix = new int*[size];
        vertices = new string[size];

        for (int i = 0; i < size; ++i)
        {
            adjMatrix[i] = new int[size];
            for (int j = 0; j < size; ++j)
            {
                inputFile >> adjMatrix[i][j];
                if (!inputFile)
                {
                    inputFile.close();
                    for (int k = 0; k < i; ++k)
                        delete[] adjMatrix[k];
                    delete[] adjMatrix;
                    delete[] vertices;
                    return false;
                }
                if (adjMatrix[i][j] < 0)
                {
                    inputFile.close();
                    for (int k = 0; k <= i; ++k)
                        delete[] adjMatrix[k];
                    delete[] adjMatrix;
                    delete[] vertices;
                    return false;
                }
            }
            vertices[i] = numberToLetters(i + 1);
        }
        inputFile.close();

        // Проверка на симметричность
        for (int i = 0; i < size; ++i)
        {
            for (int j = 0; j < size; ++j)
            {
                if (adjMatrix[i][j] != adjMatrix[j][i])
                {
                    for (int k = 0; k < size; ++k)
                        delete[] adjMatrix[k];
                    delete[] adjMatrix;
                    delete[] vertices;
                    return false;
                }
            }
        }
        return true;
    }


    // Получение индекса вершины по её имени
    int getVertexIndex(const string& name)
    {
        for (int i = 0; i < size; i++)
        {
            if (vertices[i] == name)
                return i;
        }
        return -1;
    }


    // Вывод матрицы смежности
    void printMatrix(int** matrix)
    {
        const int colWidth = 6; // Ширина столбца
        cout << string(colWidth, ' ');
        for (int j = 0; j < size; j++)
        {
            cout << setw(colWidth) << vertices[j];
        }
        cout << "\n";

        cout << string(colWidth, ' ') << string(size * colWidth, '-') << "\n";

        for (int i = 0; i < size; i++)
        {
            cout << setw(colWidth - 1) << vertices[i] << "|";
            for (int j = 0; j < size; j++)
            {
                // Inf для отсутствующих рёбер
                if (matrix[i][j] == numeric_limits<int>::max() || matrix[i][j] < 0)
                    cout << setw(colWidth) << "Inf ";
                else
                    cout << setw(colWidth) << matrix[i][j];
            }
            cout << "\n";
        }
    }


    // представление ребра
    struct Edge
    {
        int u, v, weight;
        Edge(int _u = 0, int _v = 0, int _weight = 0) : u(_u), v(_v), weight(_weight) {}
    };



    // Поиск корня множества
    int find(int* parent, int i)
    {
        if (parent[i] != i)
            parent[i] = find(parent, parent[i]);
        return parent[i];
    }

    // Объединение двух множеств
    void unionSets(int* parent, int* rank, int x, int y)
    {
        int px = find(parent, x);
        int py = find(parent, y);

        if (rank[px] < rank[py])
            parent[px] = py;
        else if (rank[px] > rank[py])
            parent[py] = px;
        else
        {
            parent[py] = px;
            rank[px]++;
        }
    }

    // Алгоритм Краскала
    void kruskal()
    {
        // Максимальное количество рёбер в графе: n*(n-1)/2
        int maxEdges = size * (size - 1) / 2;
        Edge* edges = new Edge[maxEdges];
        int edgeCount = 0;

        // Собираем все рёбра из матрицы смежности
        for (int i = 0; i < size; ++i)
        {
            for (int j = i + 1; j < size; ++j) // Избегаем дублирования рёбер и петель
            {
                if (adjMatrix[i][j] != numeric_limits<int>::max())
                {
                    edges[edgeCount] = Edge(i, j, adjMatrix[i][j]);
                    edgeCount++;
                }
            }
        }


        // Сортировка рёбер по весу
        sort(edges, edges + edgeCount, [](const Edge& a, const Edge& b)
        {
            return a.weight < b.weight;
        });

        int* parent = new int[size];
        int* rank = new int[size] {0};
        for (int i = 0; i < size; ++i)
            parent[i] = i;

        Edge* mst = new Edge[size - 1];
        int mstCount = 0;
        int mstWeight = 0;

        //  по отсортированным рёбрам
        for (int i = 0; i < edgeCount && mstCount < size - 1; ++i)
        {
            // Если вершины текущего ребра находятся в разных компонентах связности
            if (find(parent, edges[i].u) != find(parent, edges[i].v))
            {
                mst[mstCount++] = edges[i];
                mstWeight += edges[i].weight;
                unionSets(parent, rank, edges[i].u, edges[i].v);
            }
        }

        // Проверка, что MST покрывает все вершины
        int root = find(parent, 0);
        bool connected = true;
        for (int i = 1; i < size; ++i)
        {
            if (find(parent, i) != root)
            {
                connected = false;
                break;
            }
        }

        if (!connected)
        {
            cout << "ОШИБКА:Граф несвязный, MST не существует\n";
        }
        else
        {
            cout << "\nМинимальное остовное дерево (алгоритм Краскала):\n";
            cout << "Рёбра в MST:\n";
            for (int i = 0; i < mstCount; ++i)
            {

                cout << vertices[mst[i].u] << " - " << vertices[mst[i].v] << ": " << mst[i].weight << "\n";
            }
            cout << "Общий вес MST: " << mstWeight << "\n";
        }

        delete[] edges;
        delete[] mst;
        delete[] parent;
        delete[] rank;
    }

public:
    //создание пустого графа заданного размера
    Graph(int n)
    {
        initEmptyGraph(n);
    }

    // загрузка графа из файла
    Graph(const string& filename)
    {
        if (!readFromFile(filename))
        {
            cout << "Файл не может быть открыт или неверный формат\n";
            cout << "Введите размер для пустого графа: ";
            int n;
            cin >> n;
            while (n < 5 || n > 100)
            {
                cout << "Размер должен быть от 5 до 100. Введите заново: ";
                cin >> n;
            }
            initEmptyGraph(n);
        }
    }

    ~Graph()
    {
        for (int i = 0; i < size; i++)
            delete[] adjMatrix[i];
        delete[] adjMatrix;
        delete[] vertices;
    }


    // Добавление ребра между двумя вершинами с заданным весом
    bool addArc(const string& from, const string& to, int weight)
    {
        int i = getVertexIndex(from);
        int j = getVertexIndex(to);
        if (i == -1 || j == -1 || weight < 0)
            return false;
        adjMatrix[i][j] = weight;
        adjMatrix[j][i] = weight;
        return true;
    }


    // Обход графа в глубину
    bool depthFirstTraversal(const string& startName)
    {
        int start = getVertexIndex(startName);
        if (start == -1)
            return false;

        bool* visited = new bool[size] {false};
        stack<int> st;
        st.push(start);

        cout << "Порядок обхода в глубину: ";
        while (!st.empty())
        {
            int v = st.top();
            st.pop();
            if (!visited[v])
            {
                visited[v] = true;
                cout << vertices[v] << " ";
                for (int i = size - 1; i >= 0; i--)
                {
                    if (adjMatrix[v][i] != numeric_limits<int>::max() && !visited[i])
                    {
                        st.push(i);
                    }
                }
            }
        }
        cout << "\n";

        delete[] visited;
        return true;
    }


    // Вывод матрицы смежности графа
    void printAdjacencyMatrix()
    {
        printMatrix(adjMatrix);
    }

    // Выполнение алгоритма Краскала для нахождения MST
    void kruskalMST()
    {
        kruskal();
    }
};


int main()
{
    bool exit = false;
    int answer;
    Graph* graph = nullptr;

    while (!exit)
    {
        cout << "\nМЕНЮ:";
        cout << "\n1. Создать пустой граф";
        cout << "\n2. Загрузить граф из файл";
        cout << "\n3. Добавить ребро";
        cout << "\n4. Обход в глубину";
        cout << "\n5. MST по Краскалу";
        cout << "\n6. Вывести матрицу смежности";
        cout << "\n7. Выход";
        cout << "\nВЫБОР: ";
        cin >> answer;
        switch (answer)
        {
            case 1: // Создать пустой граф
            {
                int n = -1;
                while (n > 100 || n < 5)
                {
                    cout << "  \n• Введите размер графа (5..100): ";
                    cin >> n;
                }
                delete graph;
                graph = new Graph(n);
                cout << "\nУСПЕХ:ГРАФ СОЗДАН\n\n";
                break;
            }
            case 2: // Загрузить граф из файла
            {
                delete graph;
                graph = new Graph("input5.txt");
                cout << "\nУСПЕХ:ГРАФ ЗАГРУЖЕН\n\n";
                break;
            }
            case 3: // Добавить ребро
            {
                if (!graph)
                {
                    cout << "\nОШИБКА:СНАЧАЛА СОЗДАЙТЕ ГРАФ\n\n";
                    break;
                }
                string fromName, toName;
                int weight = -1;
                cout << "  \n• Введите имя первой вершины: ";
                cin >> fromName;
                cout << "\n  • Введите имя второй вершины: ";
                cin >> toName;
                cout << "\n";
                while (weight < 0)
                {
                    cout << "  • Введите вес ребра (>=0): ";
                    cin >> weight;
                    cout << "\n";
                }
                if (!graph->addArc(fromName, toName, weight))
                    cout << "\nОШИБКА:Ребро не добавлено\n\n";
                else
                    cout << "\nУСПЕХ:Ребро добавлено\n\n";
                break;
            }
            case 4: // Обход в глубину
            {
                if (!graph)
                {
                    cout << "\nОШИБКА:СНАЧАЛА СОЗДАЙТЕ ГРАФ\n\n";
                    break;
                }
                string startPoint;
                cout << "  \n• Введите имя начальной вершины: ";
                cin >> startPoint;
                cout << "\n";
                if (!graph->depthFirstTraversal(startPoint))
                    cout << "ОШИБКА:Вершина не найдена или обход не удался\n";
                break;
            }
            case 5: // MST по Краскалу
            {
                if (!graph)
                {
                    cout << "\nОШИБКА:СНАЧАЛА СОЗДАЙТЕ ГРАФ\n\n";
                    break;
                }
                graph->kruskalMST();
                cout << "\n";
                break;
            }
            case 6: // Вывести матрицу смежности
            {
                if (!graph)
                {
                    cout << "\nОШИБКА:СНАЧАЛА СОЗДАЙТЕ ГРАФ\n\n";
                    break;
                }
                cout << " \nМатрица смежности:\n";
                graph->printAdjacencyMatrix();
                cout << "\n";
                break;
            }
            case 7: // Выход
            {
                cout << "\n<- ВЫХОД\n";
                exit = true;
                break;
            }
            default:
                cout << "\nОШИБКА:НЕКОРРЕКТНЫЙ ВЫБОР\n\n";
                break;
        }
    }
    delete graph;
    return 0;
}