/* C++ application to workout the AoC 2015 day 01 problem. */
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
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
bool Day02_first_solution(std::fstream &file)
{
    // define the variables
    int h{0}, w{0}, l{0}, hw{0}, wl{0}, lh{0}, smallest{0}, total{0};

    // read the file line by line
    std::string line;
    while (std::getline(file, line))
    {
        // parse the line into h, w, l
        h = std::stoi(line.substr(0, line.find('x')));
        w = std::stoi(line.substr(line.find('x') + 1, line.find_last_of('x')));
        l = std::stoi(line.substr(line.find_last_of('x') + 1, line.find_last_of('\n')));
        // calculate the faces area
        hw = h * w;
        wl = w * l;
        lh = l * h;
        // workout the smallest
        smallest = smallestof(hw, wl, lh);
        // add the total area plus margins
        total += smallest + 2 * (hw + wl + lh);
        std::cout << "h: " << h << " w: " << w << " l: " << l
                  << " hw: " << hw << " wl: " << wl << " lh: " << lh
                  << " smallest: " << smallest << " total: " << total << std::endl;
    }
    std::cout << std::endl
              << "Total paper area is " << total << std::endl;
    return true;
}
bool Day02_second_solution(std::fstream &file)
{
    // define the variables
    int h{0}, w{0}, l{0}, s1{0}, s2{0}, bow{0}, total{0};
    // read the file line by line
    std::string line;
    while (std::getline(file, line))
    {
        // extract the h, w, l
        h = std::stoi(line.substr(0, line.find('x')));
        w = std::stoi(line.substr(line.find('x') + 1, line.find_last_of('x')));
        l = std::stoi(line.substr(line.find_last_of('x') + 1, line.find_last_of('\n')));
        // calculate smallest two dimensions
        int dimensions[3]{h, w, l};
        std::sort(dimensions, dimensions + 3);
        s1 = dimensions[0];
        s2 = dimensions[1];
        bow = h * w * l;
        total += bow + s1 + s1 + s2 + s2;
        std::cout << "h: " << h << " w: " << w << " l: " << l
                  << " s1: " << s1 << " s2: " << s2
                  << " total: " << total << std::endl;
    }
    std::cout << std::endl
              << "Total ribbon length is " << total << std::endl;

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
    std::string filename = "../data/Day02.txt";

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
        Day02_first_solution(file);
        file.clear();
        file.seekg(0, std::ios::beg);
        Day02_second_solution(file);
        file.close();
    }

    return 0;
}
