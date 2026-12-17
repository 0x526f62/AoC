#pragma GCC Diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#define DAY4
#include "common.hpp"

#include <thread>
#include <atomic>
#include <chrono>
#include <vector>
#include <signal.h>
#include <limits>
#include <functional>
#include "md5.hpp"
bool Day04_first_solution(const std::string *salt)
{
    int i = 0;
    while (true)
    {
        std::string parse = *salt + std::to_string(i);
        std::string md5sum{GetMD5String(parse)};
        if (md5sum.find("00000") == 0)
        {
            std::cout << i << std::endl;
            break;
        }
        ++i;
    }

    return true;
}
bool Day04_second_solution(const std::string *salt)
{
    int i = 0;
    while (true)
    {
        std::string parse = *salt + std::to_string(i);
        std::string md5sum{GetMD5String(parse)};
        if (md5sum.find("000000") == 0)
        {
            std::cout << i << std::endl;
            break;
        }
        ++i;
    }

    return true;
}

int main()
{

    // iwrupvqb", "00000"
    //   609043, "iwrupvqb"
    //   609043, "abcdef"
    std::string test = "abcdef";
    std::string actual = "iwrupvqb";
    Day04_first_solution(&test);
    Day04_first_solution(&actual);

    // Day04_second_solution(&test);
    Day04_second_solution(&actual);

    return 0;
}
#pragma GCC Diagnostic pop