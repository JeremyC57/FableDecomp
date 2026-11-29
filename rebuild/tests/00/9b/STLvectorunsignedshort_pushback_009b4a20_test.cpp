// 009b4a20 std::vector<unsigned short>::push_back
// Flags: default
// Leaf: ?push_back@?$vector@GV?$allocator@G@std@@@std@@QAEXABG@Z
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
template void std::vector<unsigned short>::push_back(const unsigned short&);
#include <stdio.h>
int main()
{
    std::vector<unsigned short> numbers;
    for (unsigned short i = 1; i <= 8; ++i)
        numbers.push_back(i);
    if (numbers.size() != 8) return 1;
    for (unsigned short j = 0; j < 8; ++j)
        if (numbers[j] != j+1) return 2;
    numbers.push_back(numbers[2]);
    if (numbers.size() != 9 || numbers[8] != 3) return 3;
    numbers.push_back(65535);
    if (numbers.size() != 10 || numbers[9] != 65535) return 4;
    puts("009b4a20_TEST PASS");
    return 0;
}
