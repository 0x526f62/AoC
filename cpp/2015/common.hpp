#ifndef AoC2015_COMMON_HPP
#define AoC2015_COMMON_HPP

#include <iostream>
#include <string>
#include <cstdarg>
#include <vector>
#include <fstream>
#include <algorithm>
#include <map>        // for std::map
#include <utility>    // for std::pair
#include <functional> // for std::hash
#include <stdarg.h>
#include <iomanip>

std::string check_filename(int argc, char *argv[]);
std::pair<int, int> updatecoordinates(char c, std::pair<int, int> &coordinates);
bool beenhere(const std::pair<int, int> &coordinates, const std::vector<std::pair<int, int>> &mymap);

#ifdef DAY4
// #include <openssl/md5.h>

#endif // DAY4

// Implementations of common functions to be used in all the AoC 2015 solutions

/**
 * Checks the command-line arguments passed to the program.
 *
 * @param argc The number of command-line arguments
 * @param argv An array of strings representing the command-line arguments
 *
 * @return A string indicating the filename or a default data location based on the program name
 */
std::string check_filename(int argc, char *argv[])
{
    // Check if the number of command-line arguments is equal to 1 or greater than 2
    if (argc == 1 || argc > 2)
    {
        // Print a help message and return the default data location based on the program name
        std::cout << " Usage: " << argv[0] << " [file]" << std::endl;
        std::string filename = argv[0];
        return (std::string)("./data/" + filename.substr(0, filename.find(".exe")) + ".txt");
    }
    else
    {
        // Return the string for the filename
        return argv[1];
    }
}

/**
 * Returns the smallest integer value from a variable length of arguments.
 *
 * @param ... A variable length of arguments
 * @return The smallest integer value
 */
int smallestof(int min) { return min; }
template <typename... Args>
int smallestof(int min, Args... args)
{
    int newmin = smallestof(args...);
    return (min < newmin) ? min : newmin;
}

/**
 * Updates the coordinates based on the given character.
 *
 * @param c the character representing the direction to move in
 * @param coordinates the current coordinates
 *
 * @return the updated coordinates after moving in the specified direction
 */
std::pair<int, int> updatecoordinates(char c, const std::pair<int, int> &coordinates)
{
    std::pair<int, int> newcoordinates = coordinates;
    switch (c)
    {
    case '\n':
        std::cout << std::endl;
        break;
    case '<':
        // going west
        newcoordinates.first--;
        break;
    case '>':
        // going east
        newcoordinates.first++;
        break;
    case '^':
        // going north
        newcoordinates.second++;
        break;
    case 'v':
        // going south
        newcoordinates.second--;
        break;
    default:
        break;
    }
    return newcoordinates;
}
/**
 * Checks if the given coordinates have been visited before.
 *
 * @param coordinates the coordinates to check
 * @param mymap the map of visited coordinates
 *
 * @return true if the coordinates have been visited before, false otherwise
 *
 * @throws None
 */
bool beenhere(const std::pair<int, int> &coordinates, const std::vector<std::pair<int, int>> &mymap)
{
    // check if we been here before
    if ((std::find(mymap.begin(), mymap.end(), coordinates) != mymap.end()))
    {
        return true;
    }
    else
    {
        return false;
    }
}

#ifdef DAY04

#endif // DAY04
#endif // AoC2015_COMMON_HPP
