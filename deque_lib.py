
import ctypes
import os

class PythonDeque:
    class Node:
        __slots__ = ('data', 'prev', 'next')
        def __init__(self, data):
            self.data = data
            self.prev = None
            self.next = None
    
    def __init__(self):
        self.front = None
        self.rear = None
        self.size = 0
    
    def push_front(self, val):
        node = self.Node(val)
        node.next = self.front
        if self.is_empty():
            self.rear = node
        else:
            self.front.prev = node
        self.front = node
        self.size += 1
        return True
    
    def push_rear(self, val):
        node = self.Node(val)
        node.prev = self.rear
        if self.is_empty():
            self.front = node
        else:
            self.rear.next = node
        self.rear = node
        self.size += 1
        return True
    
    def pop_front(self):
        if self.is_empty():
            return None
        val = self.front.data
        self.front = self.front.next
        if self.front:
            self.front.prev = None
        else:
            self.rear = None
        self.size -= 1
        return val
    
    def pop_rear(self):
        if self.is_empty():
            return None
        val = self.rear.data
        self.rear = self.rear.prev
        if self.rear:
            self.rear.next = None
        else:
            self.front = None
        self.size -= 1
        return val
    
    def peek_front(self):
        return self.front.data if self.front else None
    
    def peek_rear(self):
        return self.rear.data if self.rear else None
    
    def is_empty(self):
        return self.front is None
    
    def clear(self):
        while not self.is_empty():
            self.pop_front()
    
    def circular_shift(self, direction, count):
        if self.is_empty() or self.size <= 1:
            return
        count = count % self.size
        for _ in range(count):
            if direction.upper() == 'L':
                self.push_rear(self.pop_front())
            else:
                self.push_front(self.pop_rear())
    
    def get_all(self):
        elems = []
        cur = self.front
        while cur:
            elems.append(cur.data)
            cur = cur.next
        return elems
    
    def __len__(self):
        return self.size

class _CppDeque:
    def __init__(self, dll_name):
        dll_path = os.path.join(os.path.dirname(__file__), dll_name)
        
        if not os.path.exists(dll_path):
            raise FileNotFoundError(
                f"{dll_name} не найден!\n"
                f"Скомпилируйте командой:\n"
                f"g++ -shared -o {dll_name} файл.cpp -std=c++11"
            )
        
        self.lib = ctypes.CDLL(dll_path)
        
        # Настройка функций
        self.lib.createDeque.restype = ctypes.c_void_p
        self.lib.destroyDeque.argtypes = [ctypes.c_void_p]
        self.lib.pushFront.argtypes = [ctypes.c_void_p, ctypes.c_int]
        self.lib.pushFront.restype = ctypes.c_bool
        self.lib.pushRear.argtypes = [ctypes.c_void_p, ctypes.c_int]
        self.lib.pushRear.restype = ctypes.c_bool
        self.lib.popFront.argtypes = [ctypes.c_void_p]
        self.lib.popFront.restype = ctypes.c_int
        self.lib.popRear.argtypes = [ctypes.c_void_p]
        self.lib.popRear.restype = ctypes.c_int
        self.lib.peekFront.argtypes = [ctypes.c_void_p]
        self.lib.peekFront.restype = ctypes.c_int
        self.lib.peekRear.argtypes = [ctypes.c_void_p]
        self.lib.peekRear.restype = ctypes.c_int
        self.lib.isEmpty.argtypes = [ctypes.c_void_p]
        self.lib.isEmpty.restype = ctypes.c_bool
        self.lib.clear.argtypes = [ctypes.c_void_p]
        self.lib.circularShift.argtypes = [ctypes.c_void_p, ctypes.c_char, ctypes.c_int]
        self.lib.circularShift.restype = ctypes.c_bool
        self.lib.getSize.argtypes = [ctypes.c_void_p]
        self.lib.getSize.restype = ctypes.c_int
        self.lib.getAll.argtypes = [ctypes.c_void_p, ctypes.POINTER(ctypes.c_int)]
        self.lib.getAll.restype = ctypes.POINTER(ctypes.c_int)
        self.lib.freeArray.argtypes = [ctypes.POINTER(ctypes.c_int)]
        
        self.ptr = self.lib.createDeque()
    
    def push_front(self, v):
        return self.lib.pushFront(self.ptr, v)
    
    def push_rear(self, v):
        return self.lib.pushRear(self.ptr, v)
    
    def pop_front(self):
        v = self.lib.popFront(self.ptr)
        return v if v != -999 else None
    
    def pop_rear(self):
        v = self.lib.popRear(self.ptr)
        return v if v != -999 else None
    
    def peek_front(self):
        v = self.lib.peekFront(self.ptr)
        return v if v != -999 else None
    
    def peek_rear(self):
        v = self.lib.peekRear(self.ptr)
        return v if v != -999 else None
    
    def is_empty(self):
        return self.lib.isEmpty(self.ptr)
    
    def clear(self):
        self.lib.clear(self.ptr)
    
    def circular_shift(self, direction, count):
        return self.lib.circularShift(self.ptr, direction.encode(), count)
    
    def get_all(self):
        size = ctypes.c_int()
        arr = self.lib.getAll(self.ptr, ctypes.byref(size))
        elems = [arr[i] for i in range(size.value)]
        self.lib.freeArray(arr)
        return elems
    
    def __len__(self):
        return self.lib.getSize(self.ptr)
    
    def __del__(self):
        if self.ptr:
            self.lib.destroyDeque(self.ptr)

class Deque:

    
    def __init__(self, impl='python'):
        if impl == 'python':
            self._deque = PythonDeque()
        elif impl == 'cpp_dynamic':
            self._deque = _CppDeque('dynamic_deque.dll')
        elif impl == 'cpp_stl':
            self._deque = _CppDeque('stl_deque.dll')
        else:
            raise ValueError(f"Неизвестная реализация: {impl}")
    
    def push_front(self, val):
        """Добавить в начало"""
        return self._deque.push_front(val)
    
    def push_rear(self, val):
        """Добавить в конец"""
        return self._deque.push_rear(val)
    
    def pop_front(self):
        """Удалить из начала"""
        return self._deque.pop_front()
    
    def pop_rear(self):
        """Удалить из конца"""
        return self._deque.pop_rear()
    
    def peek_front(self):
        """Посмотреть первый элемент"""
        return self._deque.peek_front()
    
    def peek_rear(self):
        """Посмотреть последний элемент"""
        return self._deque.peek_rear()
    
    def is_empty(self):
        """Проверить пустоту"""
        return self._deque.is_empty()
    
    def clear(self):
        """Очистить дек"""
        return self._deque.clear()
    
    def circular_shift(self, direction, count):
        """Циклический сдвиг"""
        return self._deque.circular_shift(direction, count)
    
    def get_all(self):
        """Получить все элементы"""
        return self._deque.get_all()
    
    def __len__(self):
        return len(self._deque)


__all__ = ['Deque', 'PythonDeque']
