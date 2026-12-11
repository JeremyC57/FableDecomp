#include <cstdio>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWPARSEDITEM_CTOR_OWNER_PASS32
#include "engine/CWParsedItem.h"

long CWideString::NoStrings=0;
struct StringCounter : CWideString { static long count(){return NoStrings;} };
int main()
{
    for(unsigned pattern=0;pattern!=256;++pattern) {
        unsigned long words[5];
        std::memset(words,pattern,sizeof(words));
        CWParsedItem* item=new(words+1) CWParsedItem;
        const unsigned char* raw=reinterpret_cast<const unsigned char*>(words);
        if (StringCounter::count()!=1) return 1;
        for(unsigned i=0;i<sizeof(words);++i)
            if(raw[i]!=(i>=12 && i<16 ? 0 : pattern)) return 2;
        item->~CWParsedItem();
        if (StringCounter::count()!=0) return 3;
    }
    std::printf("256 guarded parsed-item constructions and destructions\n0043c3f0_TEST PASS\n");
}
