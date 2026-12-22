#include <iostream>
#include "hashtable.hpp"


int main()
{
    std::cout<<"Hello HashTable!\n";
    HashTable<std::string> ht;
    ht.add("C","Denise");
    ht.add("A","Simone");
    ht.add("D","Carla");

    ht.add("test","caca");
    ht.add("test2","cece");
    ht.add("test3","cici");
    ht.add("test4","coco");
    ht.add("test5","cucu");

    ht.add("test5","hahahaha");

    auto result = ht.get("test5");

    if (result.has_value()) {
        std::cout << result.value() << std::endl;
    } else {
        std::cout << "Not found!" << std::endl;
    }
    

    return 0;
}