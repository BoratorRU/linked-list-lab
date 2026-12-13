#include <iostream>
#include <clocale>
#include "list.h"

template <typename T>
void printList(Node<T>* head) {
    Node<T>* curr = head;
    while (curr != nullptr) {
        std::cout << curr->data;
        if (curr->next != nullptr) std::cout << " -> ";
        curr = curr->next;
    }
    std::cout << "\n";
}

int main() {
    setlocale(LC_ALL, "Russian");

    try {
        std::cout << "--- Тест односвязного списка ---\n";
        LinkedList<int> list;
        list.pushBack(10);
        list.pushBack(20);
        list.pushBack(30);
        list.pushFront(5);

        std::cout << "Список после вставок: ";
        printList(list.getHead());

        list.remove(20);
        std::cout << "Список после удаления 20: ";
        printList(list.getHead());
        std::cout << "\n";

        std::cout << "--- Задача 4: Середина (нечетное кол-во элементов) ---\n";
        LinkedList<int> odd_list;
        for (int x : {1, 2, 3, 4, 5}) odd_list.pushBack(x);
        printList(odd_list.getHead());

        auto mid1 = findMiddle(odd_list.getHead());
        std::cout << "Средний элемент: " << mid1[0] << "\n\n";

        std::cout << "--- Задача 4: Середина (четное кол-во элементов) ---\n";
        LinkedList<int> even_list;
        for (int x : {10, 20, 30, 40}) even_list.pushBack(x);
        printList(even_list.getHead());

        auto mid2 = findMiddle(even_list.getHead());
        std::cout << "Два средних элемента: " << mid2[0] << " и " << mid2[1] << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
