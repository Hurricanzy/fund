#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <regex>
using namespace std;


struct Node
{
    int data;
    Node* next;
    Node* prev;
};

class Double_List
{
private:
    Node* head;
public:
    Double_List() : head(nullptr) {}

    // Освобождение памяти
    void clear()
    {
        Node* current = head;
        while (current != nullptr)
        {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
    }

    // Добавление элемента в начало списка
    void Add_To_Start(int value)
    {
        Node* newNode = new Node();
        newNode->data = value;
        newNode->next = head;
        newNode->prev = nullptr;
        if (head != nullptr)
        {
            head->prev = newNode;
        }
        head = newNode;
    }

    // Инициализация списка вручную с указанием количества элементов
    void Initialize_Hand()
    {
        int n, value;
        cout << "Введите количество элементов: ";
        cin >> n;
        for (int i = 0; i < n; ++i)
        {
            cout << "Введите элемент " << (i + 1) << ": ";
            cin >> value;
            Add_To_Start(value);
        }
    }

    // Удаление всех вхождений заданного значения
    void delete_ALL(int value)
    {
        Node* current = head;
        while (current != nullptr)
        {
            if (current->data == value)
            {
                Node* to_Delete = current;
                if (current->prev != nullptr)
                    current->prev->next = current->next;
                if (current->next != nullptr)
                    current->next->prev = current->prev;
                if (current == head)
                    head = current->next;
                current = current->next;
                delete to_Delete;
            }
            else
            {
                current = current->next;
            }
        }
    }

    // Удаление (после каждого вхождения заданного элемента)
    void delete_after_all_entire(int value)
    {
        Node* current = head;
        while (current != nullptr)
        {
            if (current->data == value && current->next != nullptr)
            {
                Node* to_Delete = current->next;
                current->next = to_Delete->next;
                if (to_Delete->next != nullptr)
                {
                    to_Delete->next->prev = current;
                }
                delete to_Delete;
            }
            current = current->next;
        }
    }

    // Поиск элемента по значению
    bool search(int value)
    {
        Node* current = head;
        while (current != nullptr)
        {
            if (current->data == value)
                return true;
            current = current->next;
        }
        return false;
    }

    // Печать списка в порядке добавления
    void print_List()
    {
        Node* current = head;
        while (current != nullptr)
        {
            cout << current->data;
            current = current->next;
            if (current != nullptr)
            {
                cout << " <-> ";
            }
        }
    }

    // Оптимизации списка
    Double_List optimize()
    {
        Double_List result;
        Node* current = head;
        while (current != nullptr)
        {
            int sum = current->data;
            if (current->next != nullptr)
            {
                sum += current->next->data;
                current = current->next;
            }
            result.Add_To_Start(sum);
            current = current->next;
        }
        return result;
    }

    // Разность двух списков
    Double_List difference(Double_List& other)
    {
        Double_List result;
        Node* current = head;
        while (current != nullptr)
        {
            if (!other.search(current->data)) //возвращает true, если значение не найдено во втором списке.
            {
                result.Add_To_Start(current->data);
            }
            current = current->next;
        }
        return result;
    }
};




struct PersonName
{
    string lastName;
    string firstName;
    string middleName;

    bool operator<(const PersonName& other) const
    {
        if (lastName != other.lastName) return lastName < other.lastName;
        if (firstName != other.firstName) return firstName < other.firstName;
        return middleName < other.middleName;
    }

    bool operator>(const PersonName& other) const
    {
        if (lastName != other.lastName) return lastName > other.lastName;
        if (firstName != other.firstName) return firstName > other.firstName;
        return middleName > other.middleName;
    }

    bool operator==(const PersonName& other) const
    {
        return lastName == other.lastName && firstName == other.firstName && middleName == other.middleName;
    }
};


//структура для представления ключа (ФИО + ФИО)
struct Key
{
    PersonName person1;
    PersonName person2;

    string toString() const
    {
        return person1.lastName + " " + person1.firstName + " " + person1.middleName + " " +
            person2.lastName + " " + person2.firstName + " " + person2.middleName;
    }

    bool operator < (const Key& other) const
    {
        if (!(person1 == other.person1)) return person1 < other.person1;
        return person2 < other.person2;
    }

    bool operator > (const Key& other) const
    {
        if (!(person1 == other.person1)) return person1 > other.person1;
        return person2 > other.person2;
    }

    bool operator == (const Key& other) const
    {
        return person1 == other.person1 && person2 == other.person2;
    }
};


struct TreeNode
{
    Key key;
    Double_List lineNumbers;
    int balanceFactor;
    TreeNode* left;
    TreeNode* right;
    TreeNode(const Key& k, int line) : key(k), balanceFactor(0), left(nullptr), right(nullptr)
    {
        lineNumbers.Add_To_Start(line); // Добавляем номер строки в список
    }
};

struct AVLTree
{
    TreeNode* root;
    AVLTree() : root(nullptr) {}
};



//проверка корректности ФИО
bool isValidFullName(const string& fullName)
{
    regex fullNameRegex(R"(^[А-ЯЁ][а-яё]+ [А-ЯЁ][а-яё]+ [А-ЯЁ][а-яё]+$)");
    return regex_match(fullName, fullNameRegex);
}





// 3. Удаление заданного элемента (минимальный справа)
// Балансировка левого поддерева (оставляем без изменений)
TreeNode* balanceL(TreeNode* p, bool& h) 
{
    TreeNode* p1;
    TreeNode* p2;
    if (p->balanceFactor == -1) 
    {
        p->balanceFactor = 0;
    }
    else if (p->balanceFactor == 0) 
    {
        p->balanceFactor = 1;
        h = false;
    }
    else /*(p->balanceFactor == 1)*/ 
    {
        p1 = p->right;
        if (p1->balanceFactor >= 0) 
        { // Одиночная RR
            p->right = p1->left;
            p1->left = p;
            if (p1->balanceFactor == 0) 
            {
                p->balanceFactor = 1;
                p1->balanceFactor = -1;
                h = false;
            }
            else 
            {
                p->balanceFactor = 0;
                p1->balanceFactor = 0;
            }
            p = p1;
        }
        else 
        { // Двойная RL
            p2 = p1->left;
            p1->left = p2->right;
            p2->right = p1;
            p->right = p2->left;
            p2->left = p;
            if (p2->balanceFactor == 1)
                p->balanceFactor = -1;
            else
                p->balanceFactor = 0;
            if (p2->balanceFactor == -1)
                p1->balanceFactor = 1;
            else
                p1->balanceFactor = 0;
            p = p2;
            p2->balanceFactor = 0;
        }
        h = false;
    }
    return p;
}

// Балансировка правого поддерева (оставляем без изменений)
TreeNode* balanceR(TreeNode* p, bool& h) 
{
    TreeNode* p1;
    TreeNode* p2;

    if (p->balanceFactor == 1) 
    {
        p->balanceFactor = 0;
    }
    else if (p->balanceFactor == 0) 
    {
        p->balanceFactor = -1;
        h = false;
    }
    else /*(p->balanceFactor == -1)*/ 
    {
        p1 = p->left;
        if (p1->balanceFactor <= 0) 
        { // Одиночная LL
            p->left = p1->right;
            p1->right = p;
            if (p1->balanceFactor == 0) 
            {
                p->balanceFactor = -1;
                p1->balanceFactor = 1;
                h = false;
            }
            else 
            {
                p->balanceFactor = 0;
                p1->balanceFactor = 0;
            }
            p = p1;
        }
        else 
        { // Двойная LR
            p2 = p1->right;
            p1->right = p2->left;
            p2->left = p1;
            p->left = p2->right;
            p2->right = p;
            if (p2->balanceFactor == -1)
                p->balanceFactor = 1;
            else
                p->balanceFactor = 0;
            if (p2->balanceFactor == 1)
                p1->balanceFactor = -1;
            else
                p1->balanceFactor = 0;
            p = p2;
            p2->balanceFactor = 0;
        }
        h = false;
    }
    return p;
}

//  del поиск минимального элемента в правом поддереве
// его данные копируются в узел-замену (q), а найденный узел удаляется.
TreeNode* del(TreeNode* r, TreeNode* q, bool& h) 
{
    if (r->left != nullptr) 
    {
        r->left = del(r->left, q, h);
        if (h)
            r = balanceL(r, h);
    }
    else 
    {
        // Копируем данные найденного минимального узла в узел q
        q->key = r->key;
        // Копирование списка номеров строк: сначала очищаем список в q,
        // затем выполняем копирование с помощью оператора присваивания
        q->lineNumbers.clear();
        q->lineNumbers = r->lineNumbers;
        // Удаляем найденный узел: поднимаем его правое поддерево
        TreeNode* tmp = r;
        r = r->right;
        delete tmp;
        h = true;
    }
    return r;
}

// 3. Удаление заданного элемента (минимальный справа) (при полном совпадении ключа и номера строки)
TreeNode* deleteNode(TreeNode* p, const Key& key, int lineNumber, bool& h) 
{
    TreeNode* q;
    if (p == nullptr) 
    {
        cout << "Элемент не найден" << endl;
    }
    else if (p->key > key) 
    {
        p->left = deleteNode(p->left, key, lineNumber, h);
        if (h)
            p = balanceL(p, h);
    }
    else if (p->key < key) 
    {
        p->right = deleteNode(p->right, key, lineNumber, h);
        if (h)
            p = balanceR(p, h);
    }
    else 
    { // Ключ найден
        if (p->lineNumbers.search(lineNumber)) 
        {
            p->lineNumbers.delete_ALL(lineNumber);

            // Проверяем, стал ли список номеров строк пустым.
            {
                ostringstream oss;
                streambuf* oldBuf = cout.rdbuf(oss.rdbuf());
                p->lineNumbers.print_List();
                cout.rdbuf(oldBuf);
                // Если строка пустая, значит список пуст.
                if (oss.str().empty()) 
                {
                    q = p;
                    if (q->right == nullptr) 
                    {
                        p = q->left;
                        delete q;
                        h = true;
                    }
                    else if (q->left == nullptr) 
                    {
                        p = q->right;
                        delete q;
                        h = true;
                    }
                    else 
                    {
                        p->right = del(p->right, p, h);
                        if (h)
                            p = balanceR(p, h);
                    }
                }
                else 
                {
                    h = false;
                }
            }
        }
        else 
        {
            cout << "Номер строки не найден для данного ключа" << endl;
            h = false;
        }
    }
    return p;
}




// 2. Добавление нового элемента
TreeNode* insert(TreeNode* p, const Key& key, int lineNumber, bool& h) 
{
    if (p == nullptr) 
    {
        p = new TreeNode(key, lineNumber);
        h = true;
    }
    else if (p->key > key) 
    {
        p->left = insert(p->left, key, lineNumber, h);
        if (h) {
            switch (p->balanceFactor) 
            {
            case 0:
                p->balanceFactor = -1;
                break;
            case 1:
                p->balanceFactor = 0;
                h = false;
                break;
            case -1:
                return balanceR(p, h);
            }
        }
    }
    else if (p->key < key) 
    {
        p->right = insert(p->right, key, lineNumber, h);
        if (h) {
            switch (p->balanceFactor) 
            {
            case 0:
                p->balanceFactor = 1;
                break;
            case -1:
                p->balanceFactor = 0;
                h = false;
                break;
            case 1:
                return balanceL(p, h);
            }
        }
    }
    else 
    {
        p->lineNumbers.Add_To_Start(lineNumber);
        h = false;
    }
    return p;
}



// 4. Поиск заданного элемента по ключу
TreeNode* search(TreeNode* node, const Key& key) 
{
    if (node == nullptr || node->key == key) 
    {
        return node;
    }
    if (key < node->key) 
    {
        return search(node->left, key);
    }
    return search(node->right, key);
}




// 5. Печать
// Обратный обход и запись в файл
void postOrderPrint(TreeNode* node, ofstream& outputFile) 
{
    if (node) 
    {
        // Сначала обходим левое поддерево
        postOrderPrint(node->left, outputFile);
        // Затем обходим правое поддерево
        postOrderPrint(node->right, outputFile);

        // Выводим ключ 
        outputFile << node->key.toString() << " ";

        // чтобы получить строковое представление списка номеров строк.
        ostringstream oss;
        streambuf* oldBuf = cout.rdbuf();  // сохраняем старый буфер вывода
        cout.rdbuf(oss.rdbuf());           // перенаправляем вывод в oss
        node->lineNumbers.print_List();
        cout.rdbuf(oldBuf);                // восстанавливаем стандартный вывод

        outputFile << oss.str() << endl;
    }
}

void printToFile(const AVLTree& tree, const string& filename) 
{
    ofstream outputFile(filename);
    if (outputFile.is_open()) 
    {
        postOrderPrint(tree.root, outputFile);  // Используем обратный обход
        outputFile.close();
    }
    else 
    {
        cerr << "Ошибка в открытии файла: " << filename << endl;
    }
}






//6. Обход: прямой 
void printToScreen(TreeNode* node, int indent = 0) 
{
    if (node != nullptr) 
    {
        if (node->right) 
        {
            printToScreen(node->right, indent + 4);
        }
        if (indent) 
        {
            cout << setw(indent) << ' ';
        }
        if (node->right) cout << " /\n" << setw(indent) << ' ';
        cout << node->key.toString() << " (";

        // Вывод списка номеров строк
        node->lineNumbers.print_List();

        cout << ")" << "\n ";
        if (node->left) {
            cout << setw(indent) << ' ' << " \\\n";
            printToScreen(node->left, indent + 4);
        }
    }
}




//7. Освобождение памяти (удаление всего дерева)
void freeTree(TreeNode*& node) 
{
    if (node) 
    {
        freeTree(node->left);
        freeTree(node->right);

        // Используем метод удаления всех элементов из списка номеров строк
        node->lineNumbers.clear();

        delete node;
        node = nullptr; // Избегаем висячего указателя
    }
}




// Функция для загрузки данных из файла в AVL-дерево
bool loadDataFromFile(const string& filename, AVLTree& tree) 
{
    ifstream inputFile(filename);
    if (!inputFile.is_open()) 
    {
        cerr << "Ошибка в открытии файла: " << filename << endl;
        return false;
    }

    string line;
    int lineNumber = 1;
    while (getline(inputFile, line)) 
    {
        string lastName1, firstName1, middleName1;
        string lastName2, firstName2, middleName2;

        stringstream ss(line);
        if (ss >> lastName1 >> firstName1 >> middleName1 >> lastName2 >> firstName2 >> middleName2) 
        {
            // Формируем полные имена для проверки корректности
            string fullName1 = lastName1 + " " + firstName1 + " " + middleName1;
            string fullName2 = lastName2 + " " + firstName2 + " " + middleName2;

            if (isValidFullName(fullName1) && isValidFullName(fullName2)) 
            {
                // Создаем объекты PersonName для обоих ФИО
                PersonName person1 = { lastName1, firstName1, middleName1 };
                PersonName person2 = { lastName2, firstName2, middleName2 };
                // Формируем ключ для AVL-дерева
                Key key = { person1, person2 };
                bool h = false;
                // Вставляем новый узел в дерево. Если ключ уже существует, то в список номеров строк добавится новый номер.
                tree.root = insert(tree.root, key, lineNumber, h);
            }
            else 
            {
                cerr << "Ошибка: некорректный формат ФИО в строке " << lineNumber << endl;
            }
        }
        else 
        {
            cerr << "Ошибка формата данных в строке: " << lineNumber << endl;
        }
        lineNumber++;
    }
    inputFile.close();
    return true;
}



// 1. Инициализация (создание нового дерева с вводом данных)
void initializeTree(AVLTree& tree) 
{
    freeTree(tree.root);
    tree.root = nullptr;

    cout << "Дерево инициализировано (пустое).\n";

    int n;
    cout << "Введите количество элементов для добавления: ";
    cin >> n;

    if (n <= 0) 
    {
        cout << "Дерево осталось пустым.\n";
        return;
    }

    for (int i = 0; i < n; ++i) 
    {
        Key key;
        int lineNumber;

        // Ввод данных для первого человека
        do {
            cout << "Введите данные первого человека (Фамилия Имя Отчество): ";
            cin >> key.person1.lastName >> key.person1.firstName >> key.person1.middleName;
            string fullName1 = key.person1.lastName + " " + key.person1.firstName + " " + key.person1.middleName;
            if (!isValidFullName(fullName1)) 
            {
                cout << "Ошибка: некорректное ФИО. Повторите ввод.\n";
            }
            else 
            {
                break;
            }
        } while (true);

        // Ввод данных для второго человека
        do 
        {
            cout << "Введите данные второго человека (Фамилия Имя Отчество): ";
            cin >> key.person2.lastName >> key.person2.firstName >> key.person2.middleName;
            string fullName2 = key.person2.lastName + " " + key.person2.firstName + " " + key.person2.middleName;
            if (!isValidFullName(fullName2)) 
            {
                cout << "Ошибка: некорректное ФИО. Повторите ввод.\n";
            }
            else
            {
                break;
            }
        } while (true);

        cout << "Введите номер строки: ";
        cin >> lineNumber;

        bool h = false;
        tree.root = insert(tree.root, key, lineNumber, h);
    }
    cout << "Дерево успешно заполнено " << n << " элементами.\n";
}




int main() 
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    AVLTree tree;
    int choice;

    // Загрузка данных из файла при запуске
    if (!loadDataFromFile("input.txt", tree)) 
    {
        return 1;
    }
    do 
    {
        cout << "\nМеню:\n";
        cout << "1. Инициализация (пустого дерева)\n";
        cout << "2. Добавить новый элемент\n";
        cout << "3. Удалить элемент (минимальный справа) (при полном совпадении ключа и номера строки)\n";
        cout << "4. Найти элемент\n";
        cout << "5. Распечатать дерево в файл(обратный обход)\n";
        cout << "6. Освободить память (удалить дерево)\n";
        cout << "7. Распечатать дерево на экран\n";
        cout << "0. Выход\n";
        cout << "Введите ваш выбор: ";
        cin >> choice;
        switch (choice) 
        {
        case 1:
            initializeTree(tree);
            break;

        case 2: 
            {
            Key key;
            int lineNumber;

            // Ввод данных для первого человека
            do 
            {
                cout << "Введите данные первого человека (Фамилия Имя Отчество): ";
                cin >> key.person1.lastName >> key.person1.firstName >> key.person1.middleName;
                string fullName1 = key.person1.lastName + " " + key.person1.firstName + " " + key.person1.middleName;
                if (!isValidFullName(fullName1)) 
                {
                    cout << "Ошибка: некорректное ФИО. Повторите ввод.\n";
                }
                else 
                {
                    break;
                }
            } while (true);

            // Ввод данных для второго человека
            do {
                cout << "Введите данные второго человека (Фамилия Имя Отчество): ";
                cin >> key.person2.lastName >> key.person2.firstName >> key.person2.middleName;
                string fullName2 = key.person2.lastName + " " + key.person2.firstName + " " + key.person2.middleName;
                if (!isValidFullName(fullName2)) 
                {
                    cout << "Ошибка: некорректное ФИО. Повторите ввод.\n";
                }
                else 
                {
                    break;
                }
            } while (true);

            cout << "Введите номер строки: ";
            cin >> lineNumber;

            bool h = false;
            tree.root = insert(tree.root, key, lineNumber, h);
            cout << "Элемент добавлен.\n";
            break;
        }

        case 3: 
            {
            Key key;

            // Ввод данных для первого человека
            do {
                cout << "Введите данные первого человека (Фамилия Имя Отчество): ";
                cin >> key.person1.lastName >> key.person1.firstName >> key.person1.middleName;
                string fullName1 = key.person1.lastName + " " + key.person1.firstName + " " + key.person1.middleName;
                if (!isValidFullName(fullName1)) 
                {
                    cout << "Ошибка: некорректное ФИО. Повторите ввод.\n";
                }
                else 
                {
                    break;
                }
            } while (true);

            // Ввод данных для второго человека
            do {
                cout << "Введите данные второго человека (Фамилия Имя Отчество): ";
                cin >> key.person2.lastName >> key.person2.firstName >> key.person2.middleName;
                string fullName2 = key.person2.lastName + " " + key.person2.firstName + " " + key.person2.middleName;
                if (!isValidFullName(fullName2)) 
                {
                    cout << "Ошибка: некорректное ФИО. Повторите ввод.\n";
                }
                else 
                {
                    break;
                }
            } while (true);

            int lineNumber;
            cout << "Введите номер строки для удаления: ";
            cin >> lineNumber;

            bool h = false;
            tree.root = deleteNode(tree.root, key, lineNumber, h);
            cout << "Элемент удален (если найден ключ и номер строки).\n";
            break;
        }

        case 4: 
            {
            Key key;

            // Ввод данных для первого человека
            do {
                cout << "Введите данные первого человека (Фамилия Имя Отчество): ";
                cin >> key.person1.lastName >> key.person1.firstName >> key.person1.middleName;
                string fullName1 = key.person1.lastName + " " + key.person1.firstName + " " + key.person1.middleName;
                if (!isValidFullName(fullName1)) 
                {
                    cout << "Ошибка: некорректное ФИО. Повторите ввод.\n";
                }
                else 
                {
                    break;
                }
            } while (true);

            // Ввод данных для второго человека
            do 
            {
                cout << "Введите данные второго человека (Фамилия Имя Отчество): ";
                cin >> key.person2.lastName >> key.person2.firstName >> key.person2.middleName;
                string fullName2 = key.person2.lastName + " " + key.person2.firstName + " " + key.person2.middleName;
                if (!isValidFullName(fullName2)) 
                {
                    cout << "Ошибка: некорректное ФИО. Повторите ввод.\n";
                }
                else 
                {
                    break;
                }
            } while (true);

            TreeNode* foundNode = search(tree.root, key);
            if (foundNode) 
            {
                cout << "Элемент найден. Номера строк: ";
                foundNode->lineNumbers.print_List();
                cout << endl;
            }
            else 
            {
                cout << "Элемент не найден.\n";
            }
            break;
        }

        case 5:
            printToFile(tree, "output.txt");
            cout << "Дерево распечатано в файл output.txt\n";
            break;

        case 6:
            freeTree(tree.root);
            tree.root = nullptr;
            cout << "Память дерева освобождена.\n";
            break;

        case 7:
            cout << "Дерево:\n";
            printToScreen(tree.root);
            break;

        case 0:
            cout << "Выход.\n";
            break;

        default:
            cout << "Неверный выбор.\n";
        }
    } while (choice != 0);

    freeTree(tree.root);
    tree.root = nullptr;
    return 0;
}
