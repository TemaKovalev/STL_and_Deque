#include <iostream>
#include <deque>
#include <algorithm>

// Класс дека с использованием STL
class STLDeque {
private:
    std::deque<int> deque;
    
public:
    STLDeque() {}
    
    // Добавление в начало
    bool pushFront(int value) {
        try {
            deque.push_front(value);
            return true;
        } catch (...) {
            return false;
        }
    }
    
    // Добавление в конец
    bool pushRear(int value) {
        try {
            deque.push_back(value);
            return true;
        } catch (...) {
            return false;
        }
    }
    
    // Удаление из начала
    int popFront() {
        if (isEmpty()) return -999;
        int value = deque.front();
        deque.pop_front();
        return value;
    }
    
    // Удаление из конца
    int popRear() {
        if (isEmpty()) return -999;
        int value = deque.back();
        deque.pop_back();
        return value;
    }
    
    // Просмотр первого элемента
    int peekFront() {
        if (isEmpty()) return -999;
        return deque.front();
    }
    
    // Просмотр последнего элемента
    int peekRear() {
        if (isEmpty()) return -999;
        return deque.back();
    }
    
    // Проверка на пустоту
    bool isEmpty() {
        return deque.empty();
    }
    
    // Очистка
    void clear() {
        deque.clear();
    }
    
    // Циклический сдвиг
    bool circularShift(char direction, int count) {
        if (isEmpty() || deque.size() <= 1 || count == 0) return true;
        
        count = count % deque.size();
        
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
        outSize = deque.size();
        int* arr = new int[outSize];
        for (size_t i = 0; i < deque.size(); i++) {
            arr[i] = deque[i];
        }
        return arr;
    }
    
    int getSize() {
        return deque.size();
    }
};

// Экспортируемые функции для вызова из Python
extern "C" {
    
    __declspec(dllexport) void* createDeque() {
        return new STLDeque();
    }
    
    __declspec(dllexport) void destroyDeque(void* deque) {
        delete static_cast<STLDeque*>(deque);
    }
    
    __declspec(dllexport) bool pushFront(void* deque, int value) {
        return static_cast<STLDeque*>(deque)->pushFront(value);
    }
    
    __declspec(dllexport) bool pushRear(void* deque, int value) {
        return static_cast<STLDeque*>(deque)->pushRear(value);
    }
    
    __declspec(dllexport) int popFront(void* deque) {
        return static_cast<STLDeque*>(deque)->popFront();
    }
    
    __declspec(dllexport) int popRear(void* deque) {
        return static_cast<STLDeque*>(deque)->popRear();
    }
    
    __declspec(dllexport) int peekFront(void* deque) {
        return static_cast<STLDeque*>(deque)->peekFront();
    }
    
    __declspec(dllexport) int peekRear(void* deque) {
        return static_cast<STLDeque*>(deque)->peekRear();
    }
    
    __declspec(dllexport) bool isEmpty(void* deque) {
        return static_cast<STLDeque*>(deque)->isEmpty();
    }
    
    __declspec(dllexport) void clear(void* deque) {
        static_cast<STLDeque*>(deque)->clear();
    }
    
    __declspec(dllexport) bool circularShift(void* deque, char direction, int count) {
        return static_cast<STLDeque*>(deque)->circularShift(direction, count);
    }
    
    __declspec(dllexport) int getSize(void* deque) {
        return static_cast<STLDeque*>(deque)->getSize();
    }
    
    __declspec(dllexport) int* getAll(void* deque, int* size) {
        int s;
        int* arr = static_cast<STLDeque*>(deque)->getAll(s);
        *size = s;
        return arr;
    }
    
    __declspec(dllexport) void freeArray(int* arr) {
        delete[] arr;
    }
}
