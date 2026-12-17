#include <string>
#include <iostream>
#include <algorithm>

#define DAY4
#include "common.hpp"

int main(void)
{
    bool part2 = true;
    std::string input = "iwrupvqb";
    int index{1};
    while (true)
    {
        std::string parse = input + std::to_string(index);
        std::string md5sum{getMD5(parse)};
        if ((!part2 && (md5sum.find("00000") == 0)) ||
            (part2 && (md5sum.find("000000") == 0)))
        {
            std::cout << index << std::endl;
            break;
        }
        ++index;
    }

    return 0;
}