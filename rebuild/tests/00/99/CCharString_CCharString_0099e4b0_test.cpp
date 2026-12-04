#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include <new>
#include <stdio.h>

long CCharString::NoStrings=0;
class Counter : public CCharString {
public:
    static long& live() { return NoStrings; }
};

int main()
{
    Counter::live()=5;
    for (long n=0;n<32;++n) {
        void* slot=&slot;
        CCharString* value=new (&slot) CCharString();
        if(reinterpret_cast<void*>(value)!=&slot || slot || Counter::live()!=6+n) return 1;
    }
    puts("PASS_CTOR_OK"); return 0;
}
