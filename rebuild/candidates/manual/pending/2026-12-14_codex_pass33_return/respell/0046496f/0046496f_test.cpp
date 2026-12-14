#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"

#ifdef FABLE_TEST_LINK_SUBJECT
template<> unsigned long* std::vector<unsigned long>::erase(unsigned long*, unsigned long*);
#endif

int main()
{
    typedef std::vector<unsigned long> KillList;
    KillList empty;
    if (empty.erase(empty.begin(), empty.end()) != empty.end() || empty.begin() != 0)
        return 4;
    for (unsigned int count = 1; count <= 8; ++count) {
        for (unsigned int first = 0; first <= count; ++first) {
            for (unsigned int last = first; last <= count; ++last) {
                KillList killed(count, 0UL);
                for (unsigned int i = 0; i < count; ++i)
                    killed[i] = i + 10;
                unsigned long* begin = killed.begin();
                if (killed.erase(begin + first, begin + last) != begin + first)
                    return 1;
                if (killed.begin() != begin || killed.size() != count - last + first ||
                    killed.capacity() != count)
                    return 2;
                for (unsigned int i = 0; i < killed.size(); ++i) {
                    unsigned int original = i < first ? i : i + last - first;
                    if (killed[i] != original + 10)
                        return 3;
                }
            }
        }
    }
    puts("0046496f_TEST PASS");
    return 0;
}
