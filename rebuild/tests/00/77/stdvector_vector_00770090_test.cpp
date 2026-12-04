#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include <stdio.h>
static unsigned destroyed;
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const CCharString& rhs) : PStringData(0) {}
CCharString::~CCharString() {++destroyed;}
int main() {
    typedef std::pair<CCharString,CCharString> Pair;
    for (unsigned n=0;n<=30;++n) {
        unsigned before=0;
        {
            std::vector<Pair> strings;
            for(unsigned i=0;i<n;++i) {Pair names;strings.push_back(names);}
            before=destroyed;
        }
        if(destroyed-before!=2*n)return 1;
    }
    puts("00770090_TEST PASS");return 0;
}
