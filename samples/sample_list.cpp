
#include <iostream>
#include "mylist.h"

using namespace std;

int main() {
    cout << "\n\nСписок с нечетным количеством элементов";
    MyList<int> list1;

    list1.push_back(10);
    list1.push_back(20);
    list1.push_back(30);
    list1.push_back(40);
    list1.push_back(50);

    cout << "\nList 1: ";
    for (auto it = list1.begin(); it != list1.end(); ++it) {
        cout << *it << " ";
    }

    cout << "\nСредний элемент: ";
    list1.find_middle();

    cout << "\n\nСписок с четным количеством элементов";
    MyList<int> list2;

    list2.push_back(10);
    list2.push_back(20);
    list2.push_back(30);
    list2.push_back(40);

    cout << "\nList 2: ";
    for (auto it = list2.begin(); it != list2.end(); ++it) {
        cout << *it << " ";
    }

    cout << "\nСредние элементы: ";
    list2.find_middle();

    cout << "\n\nПустой список";
    MyList<int> list3;

    cout << "\nList 3: ";
    list3.find_middle();

    cout << endl;

    return 0;
}
