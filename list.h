#pragma once
#include <iostream>
#include <stdexcept>
#include <vector>

template <typename T>
struct Node {
    T data;
    Node* next;
    Node(const T& val, Node* nxt = nullptr) : data(val), next(nxt) {}
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;

public:
    LinkedList() : head(nullptr) {}

    ~LinkedList() {
        clear();
    }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    bool isEmpty() const {
        return head == nullptr;
    }

    Node<T>* getHead() const {
        return head;
    }

    //Вставка в начало 
    void pushFront(const T& val) {
        head = new Node<T>(val, head);
    }

    //Вставка в конец
    void pushBack(const T& val) {
        Node<T>* new_node = new Node<T>(val);
        if (isEmpty()) {
            head = new_node;
            return;
        }
        Node<T>* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = new_node;
    }

    //Удаление первого элемента 
    void popFront() {
        if (isEmpty()) {
            throw std::underflow_error("Список пуст");
        }
        Node<T>* temp = head;
        head = head->next;
        delete temp;
    }

    //Удаление первого вхождения элемента по значению
    bool remove(const T& val) {
        if (isEmpty()) return false;

        if (head->data == val) {
            popFront();
            return true;
        }

        Node<T>* curr = head;
        while (curr->next != nullptr && curr->next->data != val) {
            curr = curr->next;
        }

        if (curr->next == nullptr) return false;

        Node<T>* to_delete = curr->next;
        curr->next = to_delete->next;
        delete to_delete;
        return true;
    }

    //Поиск элемента в списке
    bool contains(const T& val) const {
        Node<T>* curr = head;
        while (curr != nullptr) {
            if (curr->data == val) return true;
            curr = curr->next;
        }
        return false;
    }

    T& front() {
        if (isEmpty()) {
            throw std::underflow_error("Список пуст");
        }
        return head->data;
    }

    void clear() {
        while (!isEmpty()) {
            popFront();
        }
    }
};

//Задача 4: Найти средний элемент в списке за 1 проход и O(1) памяти
template <typename T>
std::vector<T> findMiddle(Node<T>* head) {
    if (head == nullptr) {
        throw std::underflow_error("Нельзя найти середину пустого списка");
    }

    Node<T>* slow = head;
    Node<T>* fast = head;
    Node<T>* prev_slow = nullptr;

    while (fast != nullptr && fast->next != nullptr) {
        prev_slow = slow;
        slow = slow->next;
        fast = fast->next->next;
    }

    // Если fast == nullptr, элементов четное количество, тогда два средних
    if (fast == nullptr) {
        return { prev_slow->data, slow->data };
    }
    // Если fast->next == nullptr, элементов нечетное количество, тогда один средний
    return { slow->data };
}
