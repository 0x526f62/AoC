/* C++ application to workout the AoC 2015 day 01 problem. */
#include <iostream>
#include <fstream>
#include <string>
#include "common.hpp"

/**
 * Reads a file character by character and calculates the floor number based on the parentheses.
 *
 * @param file A reference to an input file stream.
 *
 * @return Returns true if the function executes successfully.
 *
 * @throws None
 */
bool Day01_first_solution(std::fstream &file)
{
    // read the file character by character
    char c;
    int floor = 0;
    while (file.get(c))
    {
        std::cout << c;
        switch (c)
        {
        case '\n':
            std::cout << std::endl;
            break;
        case '(':
            floor++;
            break;
        case ')':
            floor--;
            break;
        default:
            break;
        }
    }
    std::cout << std::endl
              << "The floor is " << floor << std::endl;
    return true;
}
bool Day05_second_solution(std::fstream &file)
{
    // read the file character by character
    char c;
    int floor = 0;
    int count = 0;
    while (file.get(c))
    {
        // std::cout << c;
        count++;
        switch (c)
        {
        case '\n':
            std::cout << std::endl;
            break;
        case '(':
            ++floor;
            if (floor == -1)
            {
                std::cout << std::endl
                          << "The character is " << count << std::endl;
                return true;
            }
            break;
        case ')':
            --floor;
            if (floor == -1)
            {
                std::cout << std::endl
                          << "The character is " << count << std::endl;
                return true;
            }
            break;
        default:
            break;
        }
    }
    std::cout << std::endl
              << "The floor is " << floor << std::endl;
    return true;
}

/**
 * The main function of the C++ program.
 *
 * @param argc the number of command-line arguments
 * @param argv an array of command-line arguments
 * @return the exit status of the program
 */
int main(void)
{

    // collect the filename string from the argv[1] argument
    std::string filename = "../data/Day01.txt";

    // open the file
    std::fstream file(filename, std::ios::in);

    if (!file.is_open())
    {
        // error opening the file
        std::cout << "Error opening file " << filename << std::endl;
        return 1;
    }
    else
    {
        Day01_first_solution(file);
        file.clear();
        file.seekg(0, std::ios::beg);
        Day05_second_solution(file);
        file.close();
    }

    return 0;
}
