#include "suffix_array/SuffixArray.h"

#include <cstddef>
#include <iostream>


int main()
{
    std::size_t length = 0;
    std::size_t capacity = 16;
    char* text = new char[capacity];

    while (true)
    {
        char character;
        std::cin.get(character);
        if (!std::cin || character == '\n') break;

        if (length == capacity)
        {
            capacity *= 2;
            char* expanded = new char[capacity];
            for (std::size_t i = 0; i < length; i++) expanded[i] = text[i];
            delete[] text;
            text = expanded;
        }

        text[length] = character;
        length++;
    }

    if (!std::cin && length == 0)
    {
        delete[] text;
        return 0;
    }

    std::size_t* suffixArray = new std::size_t[length];
    for (std::size_t i = 0; i < length; i++) suffixArray[i] = length;
    BuildSuffixArray(text, length, suffixArray, std::cout);
    delete[] text;

    for (std::size_t i = 0; i < length; i++)
    {
        if (suffixArray[i] < length) continue;
        std::cerr << "The builder did not return a complete suffix array.\n";
        delete[] suffixArray;
        return 1;
    }

    std::cout << "Suffix array:";
    for (std::size_t i = 0; i < length; i++) std::cout << ' ' << suffixArray[i];
    std::cout << '\n';

    delete[] suffixArray;
    return 0;
}
