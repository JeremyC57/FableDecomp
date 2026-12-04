#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include <stdio.h>
#include <string.h>
class CharVectorProbe : public std::vector<char> {
public:
    void add(unsigned at, unsigned count, char value) {
        _M_insert_overflow(at ? begin()+at : begin(), value, std::__true_type(), count, at==size());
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
    puts("0040f6b0_TEST PASS");
    return 0;
}
