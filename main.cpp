#include "list.h"
#include <iostream>

int main()
{
    List list;

    if (!list.creat_list("inlet.in"))
    {
        std::cerr << "Error reading inlet.in\n";
        return 1;
    }

    list.serialize_binary("out.bin");

    List loaded;
    loaded.deserialize_binary("out.bin");

    std::cout << "Check data inlet.in\n";
    loaded.print();

    return 0;
}