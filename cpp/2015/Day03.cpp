/* C++ application to workout the AoC 2015 day 01 problem. */

#include "common.hpp"

/**
 * reads a character and calculates moves and deliverys counting and displaying the number of houses visited.
 *
 * @param file A reference to an input file stream.
 *
 * @return Returns true if the function executes successfully.
 *
 * @throws None
 */
bool Day03_first_Solution(std::fstream &file)
{
    // define the variables for the house coordinates.
    std::pair<int, int> coordinates{std::make_pair(0, 0)};
    // define variable to hold each character.
    char c;
    // declair the map to hold the coordinates visited.
    std::vector mymap = std::vector<std::pair<int, int>>();

    // read the file character by character
    while (file.get(c))
    {
        coordinates = updatecoordinates(c, coordinates);
        if (!beenhere(coordinates, mymap))
            mymap.push_back(coordinates);
    }
    std::cout << std::endl
              << "Part 1 The number of houses is " << mymap.size() << std::endl;
    return true;
}

bool Day03_second_Solution(std::fstream &file)
{
    // define the variables for the house coordinates.
    int santacount, robotcount;
    std::pair<int, int> santa{std::make_pair(0, 0)}, robot{std::make_pair(0, 0)};
    // define variable to hold each character.
    char s, r;
    // declair the map to hold the coordinates visited.
    std::vector santamap = std::vector<std::pair<int, int>>();
    std::vector robotmap = std::vector<std::pair<int, int>>();
    std::vector combinedmap = std::vector<std::pair<int, int>>();

    // read the file character by character
    while (file.get(s) && file.get(r))
    {
        // std::cout << s << r;

        santa = updatecoordinates(s, santa);
        if (!beenhere(santa, santamap))
            santamap.push_back(santa);
        if (!beenhere(santa, combinedmap))
            combinedmap.push_back(santa);
        robot = updatecoordinates(r, robot);
        if (!beenhere(robot, robotmap))
            robotmap.push_back(robot);
        if (!beenhere(robot, combinedmap))
            combinedmap.push_back(robot);
    }
    std::cout << std::endl
              << "Part 2 The number of houses is " << combinedmap.size() << std::endl;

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
    std::string filename = "../data/Day03.txt";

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
        Day03_first_Solution(file);
        file.clear();
        file.seekg(0, std::ios::beg);
        Day03_second_Solution(file);
        file.close();
    }

    return 0;
}
