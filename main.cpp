#include <iostream>
#include <memory_resource>
#include "include/double_linked_list.h"
#include "include/custom_memory_resource.h"

struct Person {
    std::string name;
    int age;
    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        os << "Person{name: " << p.name << ", age: " << p.age << "}";
        return os;
    }
};

int main() {
    CustomMemoryResource custom_resource(1024);

    DoublyListSimple<int> int_list(&custom_resource);
    int_list.push_back(10);
    int_list.push_back(20);
    int_list.push_front(5);
    int_list.push_at(1, 15);

    std::cout << "Список int: ";
    for (auto& val : int_list) {
        std::cout << val << " ";
    }
    std::cout << "\n";

    DoublyListSimple<Person> person_list(&custom_resource);
    person_list.push_back({"Aidar", 18});
    person_list.push_back({"Maksim", 19});
    person_list.push_front({"Dinar", 33});

    std::cout << "Список Person:\n";
    for (auto& p : person_list) {
        std::cout << p << "\n";
    }

    int removed_int = int_list.pop_back();
    std::cout << "Удалён последний int: " << removed_int << "\n";

    Person removed_person = person_list.pop_front();
    std::cout << "Удалён первый Person: " << removed_person << "\n";
    return 0;
}
