#include <iostream>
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

// Меню программы
int main() 
{
    Double_List list1, list2, result;
    int choice, value;
    do 
    {
        cout << "\nМеню:\n";
        cout << "1. Инициализация списка\n";
        cout << "2. Освобождение памяти\n";
        cout << "3. Добавить элемент в начало\n";
        cout << "4. Удалить все вхождения элемента\n";
        cout << "5. Удаление (после каждого вхождения заданного)\n";
        cout << "6. Поиск элемента\n";
        cout << "7. Печать списка\n";
        cout << "8. Разность двух списков\n";
        cout << "9. Оптимизация списка\n";  
        cout << "10. Выход\n";
        cout << "Введите ваш выбор: ";
        cin >> choice;

        switch (choice) 
        {
            case 1:
                list1.clear(); 
                list1.Initialize_Hand();
                break;
            case 2:
                list1.clear();
                cout << "Память освобождена.\n";
                break;
            case 3:
                cout << "Введите элемент для добавления: ";
                cin >> value;
                list1.Add_To_Start(value);  
                break;
            case 4:
                cout << "Введите элемент для удаления всех вхождений: ";
                cin >> value;
                list1.delete_ALL(value);
                break;
            case 5:
                cout << "Введите элемент, после каждого вхождения которого будет удален следующий элемент: ";
                cin >> value;
                list1.delete_after_all_entire(value);
                break;
            case 6:
                cout << "Введите элемент для поиска: ";
                cin >> value;
                if (list1.search(value)) 
                {
                    cout << "Элемент найден.\n";
                } 
                else 
                {
                    cout << "Элемент не найден.\n";
                }
                break;
            case 7:
                cout << "Список: ";
                list1.print_List(); 
                break;
            case 8:
                cout << "Создание второго списка для вычисления разности.\n";
                list2.clear();
                list2.Initialize_Hand();
                result = list1.difference(list2);
                cout << "Разность списков: ";
                result.print_List(); 
                break;
            case 9:
                cout << "Оптимизация списка.\n";
                result = list1.optimize();
                cout << "Оптимизированный список: ";
                result.print_List();
                break;
            case 10:
                cout << "Выход из программы.\n";
                break;
            default:
                cout << "Неверный выбор.\n";
        }
    } while (choice != 10);
    return 0;
}
