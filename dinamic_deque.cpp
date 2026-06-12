#include <iostream>
#include <stdexcept>

// Структура узла
struct Node {
    int data;
    Node* prev;
    Node* next;
    
    Node(int val) : data(val), prev(nullptr), next(nullptr) {}
};

// Класс дека на динамической памяти
class DynamicDeque {
private:
    Node* front;
    Node* rear;
    int size;
    
public:
    DynamicDeque() : front(nullptr), rear(nullptr), size(0) {}
    
    ~DynamicDeque() {
        clear();
    }
    
    // Добавление в начало
    bool pushFront(int value) {
        try {
            Node* newNode = new Node(value);
            newNode->next = front;
            
            if (isEmpty()) {
                rear = newNode;
            } else {
                front->prev = newNode;
            }
            
            front = newNode;
            size++;
            return true;
        } catch (...) {
            return false;
        }
    }
    
    // Добавление в конец
    bool pushRear(int value) {
        try {
            Node* newNode = new Node(value);
            newNode->prev = rear;
            
            if (isEmpty()) {
                front = newNode;
            } else {
                rear->next = newNode;
            }
            
            rear = newNode;
            size++;
            return true;
        } catch (...) {
            return false;
        }
    }
    
    // Удаление из начала
    int popFront() {
        if (isEmpty()) return -999; // код ошибки
        
        Node* temp = front;
        int value = temp->data;
        front = front->next;
        
        if (front == nullptr) {
            rear = nullptr;
        } else {
            front->prev = nullptr;
        }
        
        delete temp;
        size--;
        return value;
    }
    
    // Удаление из конца
    int popRear() {
        if (isEmpty()) return -999;
        
        Node* temp = rear;
        int value = temp->data;
        rear = rear->prev;
        
        if (rear == nullptr) {
            front = nullptr;
        } else {
            rear->next = nullptr;
        }
        
        delete temp;
        size--;
        return value;
    }
    
    // Просмотр первого элемента
    int peekFront() {
        if (isEmpty()) return -999;
        return front->data;
    }
    
    // Просмотр последнего элемента
    int peekRear() {
        if (isEmpty()) return -999;
        return rear->data;
    }
    
    // Проверка на пустоту
    bool isEmpty() {
        return front == nullptr;
    }
    
    // Очистка
    void clear() {
        while (!isEmpty()) {
            popFront();
        }
    }
    
    // Циклический сдвиг
    bool circularShift(char direction, int count) {
        if (isEmpty() || size <= 1 || count == 0) return true;
        
        count = count % size;
        
        for (int i = 0; i < count; i++) {
            if (direction == 'L' || direction == 'l') {
                int val = popFront();
                if (val != -999) pushRear(val);
            } else if (direction == 'R' || direction == 'r') {
                int val = popRear();
                if (val != -999) pushFront(val);
            } else {
                return false;
            }
        }
        return true;
    }
    
    // Получить все элементы
    int* getAll(int& outSize) {
        outSize = size;
        int* arr = new int[size];
        Node* current = front;
        int i = 0;
        while (current != nullptr) {
            arr[i++] = current->data;
            current = current->next;
        }
        return arr;
    }
    
    int getSize() {
        return size;
    }
};

// Экспортируемые функции для вызова из Python
extern "C" {
    
    __declspec(dllexport) void* createDeque() {
        return new DynamicDeque();
    }
    
    __declspec(dllexport) void destroyDeque(void* deque) {
        delete static_cast<DynamicDeque*>(deque);
    }
    
    __declspec(dllexport) bool pushFront(void* deque, int value) {
        return static_cast<DynamicDeque*>(deque)->pushFront(value);
    }
    
    __declspec(dllexport) bool pushRear(void* deque, int value) {
        return static_cast<DynamicDeque*>(deque)->pushRear(value);
    }
    
    __declspec(dllexport) int popFront(void* deque) {
        return static_cast<DynamicDeque*>(deque)->popFront();
    }
    
    __declspec(dllexport) int popRear(void* deque) {
        return static_cast<DynamicDeque*>(deque)->popRear();
    }
    
    __declspec(dllexport) int peekFront(void* deque) {
        return static_cast<DynamicDeque*>(deque)->peekFront();
    }
    
    __declspec(dllexport) int peekRear(void* deque) {
        return static_cast<DynamicDeque*>(deque)->peekRear();
    }
    
    __declspec(dllexport) bool isEmpty(void* deque) {
        return static_cast<DynamicDeque*>(deque)->isEmpty();
    }
    
    __declspec(dllexport) void clear(void* deque) {
        static_cast<DynamicDeque*>(deque)->clear();
    }
    
    __declspec(dllexport) bool circularShift(void* deque, char direction, int count) {
        return static_cast<DynamicDeque*>(deque)->circularShift(direction, count);
    }
    
    __declspec(dllexport) int getSize(void* deque) {
        return static_cast<DynamicDeque*>(deque)->getSize();
    }
    
    __declspec(dllexport) int* getAll(void* deque, int* size) {
        int s;
        int* arr = static_cast<DynamicDeque*>(deque)->getAll(s);
        *size = s;
        return arr;
    }
    
    __declspec(dllexport) void freeArray(int* arr) {
        delete[] arr;
    }
}
