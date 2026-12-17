#include <iostream>
#include <cassert>
#include "common.hpp"
void test_check_filename()
{
    // Test case 1: No command-line arguments
    {
        int argc = 1;
        char *argv[] = {(char *)"program"};
        std::string expected = "./data/program.txt";
        std::string result = check_filename(argc, argv);
        assert(result == expected);
    }

    // Test case 2: More than 2 command-line arguments
    {
        int argc = 3;
        char *argv[] = {(char *)"program", (char *)"file", (char *)"extra"};
        std::string expected = "./data/program.txt";
        std::string result = check_filename(argc, argv);
        assert(result == expected);
    }

    // Test case 3: 1 command-line argument
    {
        int argc = 2;
        char *argv[] = {(char *)"program", (char *)"file"};
        std::string expected = "file";
        std::string result = check_filename(argc, argv);
        assert(result == expected);
    }
}

void test_smallestof()
{

    // Test case 1: Single argument
    {
        int result = smallestof(5);
        assert(result == 5);
        std::cout << "Test case 1 passed" << std::endl;
    }

    // Test case 2: Multiple arguments
    {
        int result = smallestof(5, 3, 8, 2);
        assert(result == 2);
        std::cout << "Test case 2 passed" << std::endl;
    }

    // Test case 3: Negative integers
    {
        int result = smallestof(-5, -3, -8, -2);
        assert(result == -8);
        std::cout << "Test case 3 passed" << std::endl;
    }

    // Add more test cases as needed
}
void test_updatecoordinates()
{
    std::pair<int, int> coordinates = {0, 0};

    // Test moving west
    assert(updatecoordinates('<', coordinates) == std::make_pair(-1, 0));

    // Test moving east
    assert(updatecoordinates('>', coordinates) == std::make_pair(0, 0));

    // Test moving north
    assert(updatecoordinates('^', coordinates) == std::make_pair(0, 1));

    // Test moving south
    assert(updatecoordinates('v', coordinates) == std::make_pair(0, 0));

    std::cout << "All tests passed!" << std::endl;
}

#include <iostream>
#include <vector>
#include <cassert>

void test_beenhere()
{
    // Test case 1: Empty map, coordinates not visited before
    std::vector<std::pair<int, int>> map1;
    std::pair<int, int> coordinates1 = std::make_pair(1, 2);
    assert(beenhere(coordinates1, map1) == false);

    // Test case 2: Empty map, coordinates visited before
    std::vector<std::pair<int, int>> map2;
    std::pair<int, int> coordinates2 = std::make_pair(1, 2);
    map2.push_back(coordinates2);
    assert(beenhere(coordinates2, map2) == true);

    // Test case 3: Non-empty map, coordinates visited before
    std::vector<std::pair<int, int>> map3;
    std::pair<int, int> coordinates3 = std::make_pair(3, 4);
    map3.push_back(coordinates3);
    assert(beenhere(coordinates3, map3) == true);

    // Test case 4: Non-empty map, coordinates not visited before
    std::vector<std::pair<int, int>> map4;
    std::pair<int, int> coordinates4 = std::make_pair(5, 6);
    map4.push_back(std::make_pair(1, 2));
    map4.push_back(std::make_pair(3, 4));
    assert(beenhere(coordinates4, map4) == false);

    std::cout << "All test cases passed!" << std::endl;
}

int main()
{
    test_check_filename();
    test_smallestof();
    test_updatecoordinates();
    test_beenhere();
    std::cout << "All tests passed!" << std::endl;
    return 0;
}