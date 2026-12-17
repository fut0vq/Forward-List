#ifndef FORWARD_LIST_MYLIST_H
#define FORWARD_LIST_MYLIST_H

#include <iostream>
using namespace std;

template <typename T>
class MyList {
    struct Node {
        T data = T();
        Node* next = nullptr;

        Node(const T& value) {
            data = value;
        }
    };

    Node* first = nullptr;

public:
    MyList() {}

    // конструктор копирования
    MyList(const MyList& other) {
        Node* cur = other.first;

        while (cur != nullptr) {
            push_back(cur->data);
            cur = cur->next;
        }
    }

    // деструктор
    ~MyList() {
        clear();
    }

    // оператор присваивания
    MyList& operator=(const MyList& other) {
        if (this == &other) {
            return *this;
        }
        clear();
        Node* cur = other.first;
        while (cur != nullptr) {
            push_back(cur->data);
            cur = cur->next;
        }
        return *this;
    }

    // добавление элемента в начало
    void push_front(const T& value) {
        Node* newNode = new Node(value);

        newNode->next = first;
        first = newNode;
    }

    // добавление элемента в конец
    void push_back(const T& value) {
        Node* newNode = new Node(value);

        if (first == nullptr) {
            first = newNode;
            return;
        }
        Node* cur = first;
        while (cur->next != nullptr) {
            cur = cur->next;
        }
        cur->next = newNode;
    }

    // получение указателя на n-й элемент
    Node* get_node(int index) {
        if (index < 0) {
            return nullptr;
        }
        Node* cur = first;
        for (int i = 0; i < index; i++) {
            if (cur == nullptr) {
                return nullptr;
            }
            cur = cur->next;
        }
        return cur;
    }

    // добавление элемента на выбранную позицию
    void insert(int index, const T& value) {
        if (index < 0) {
            return;
        }
        if (index == 0) {
            push_front(value);
            return;
        }
        Node* cur = get_node(index - 1);
        if (cur == nullptr) {
            return;
        }
        Node* newNode = new Node(value);
        newNode->next = cur->next;
        cur->next = newNode;
    }

    // удаление первого элемента
    void pop_front() {
        if (first == nullptr) {
            return;
        }
        Node* temp = first;
        first = first->next;
        delete temp;
    }

    // очистка списка
    void clear() {
        while (first != nullptr) {
            pop_front();
        }
    }

    // проверка на пустоту
    bool empty() const {
        return first == nullptr;
    }

    // количество элементов
    int size() const {
        int count = 0;
        Node* cur = first;
        while (cur != nullptr) {
            count++;
            cur = cur->next;
        }
        return count;
    }

    void find_middle() const {
        if (first == nullptr) {
            cout << "List is empty";
            return;
        }
        Node* slow = first;
        Node* fast = first;
        Node* prev = nullptr;
        while (fast != nullptr && fast->next != nullptr) {
            prev = slow;
            slow = slow->next;
            fast = fast->next->next;
        }
        if (fast == nullptr) {
            cout << prev->data << " " << slow->data;
        }
        else {
            cout << slow->data;
        }
    }

    class iterator {
        Node* cur;

    public:
        iterator(Node* cur) : cur(cur) {}

        T& operator*() const {
            return cur->data;
        }

        iterator& operator++() {
            cur = cur->next;
            return *this;
        }

        iterator operator++(int) {
            iterator copy(*this);
            cur = cur->next;
            return copy;
        }

        friend bool operator!=(const iterator& i1, const iterator& i2) {
            return i1.cur != i2.cur;
        }

        friend bool operator==(const iterator& i1, const iterator& i2) {
            return i1.cur == i2.cur;
        }
    };

    iterator begin() const {
        return iterator(first);
    }

    iterator end() const {
        return iterator(nullptr);
    }
};

#endif