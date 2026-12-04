#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include <stdio.h>
#include <string.h>
template void std::vector<char>::_M_insert_overflow(char*, const char&, const std::__true_type&, unsigned int, bool);
class CharVectorProbe : public std::vector<char> {
public:
    void add(unsigned at, unsigned count, char value) {
        _M_fill_insert(at ? begin()+at : begin(), count, value);
    }
};
int main() {
    for (unsigned seed=0; seed<110; ++seed) {
        CharVectorProbe vec;
        char expected[160];
        unsigned length=0;
        for (unsigned step=0; step<19; ++step) {
            unsigned add=(seed*7+step)%7;
            unsigned at = (seed+step*23)%(length+1);
            char c=(char)(seed*89+step);
            vec.add(at,add,c);
            if (add) {
                memmove(expected+at+add,expected+at,length-at);
                memset(expected+at,(unsigned char)c,add);
            }
            length+=add;
            if (vec.size()!=length || (length && memcmp(vec.begin(),expected,length))) return 1;
        }
    }
    puts("004110d0_TEST PASS");
    return 0;
}
