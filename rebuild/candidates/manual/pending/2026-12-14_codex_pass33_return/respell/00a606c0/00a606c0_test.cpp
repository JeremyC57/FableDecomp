#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CHECKSUM_ENTRY_PASS33
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CChecksumCacheFile.h"

// Fidelity: scaffolding, not retail. Expose the private mapped type for explicit instantiation.
struct CChecksumEntryAccess {
    typedef CChecksumCacheFile::CEntry Entry;
};
typedef CChecksumEntryAccess::Entry Entry;
FABLE_STATIC_ASSERT(sizeof(Entry) == 32);

#include <new>
#include <stdio.h>
#include <string.h>
namespace std {
template<class T> T FABLE_FASTCALL __default_constructed(T*);
template<class T> T FABLE_FASTCALL __default_constructed_aux(T*, const __false_type&);
}

#ifndef FABLE_TEST_LINK_DATE
static unsigned long invoked;
static unsigned long date_word;
inline CDateAndTime::CDateAndTime()
    : Year(date_word), Month(date_word+1), Day(date_word+2), Hour(date_word+3),
      Minute(date_word+4), Second(date_word+5), Millisecond(date_word+6)
{
    ++invoked;
}
#endif

int main()
{
#ifndef FABLE_TEST_LINK_DATE
    CDateAndTime control;
    if (invoked!=1 || sizeof control!=28) return 6;
    invoked=0;
#endif
    for (unsigned long i=0; i<4096; ++i) {
        unsigned long storage[10];
        const unsigned long guard=0x01010101UL*(i & 255);
        memset(storage,(int)i,sizeof storage);
#ifndef FABLE_TEST_LINK_DATE
        date_word=(i*65537UL)^0x4711;
#endif
        // The tag pointer is unused. Never inspect the indeterminate checksum in a returned entry.
        Entry* tag=(i & 1) ? static_cast<Entry*>(static_cast<void*>(storage+1)) : 0;
        Entry* result=new (storage+1) Entry(std::__default_constructed_aux(tag,std::__false_type()));
        if (static_cast<void*>(result)!=static_cast<void*>(storage+1)) return 1;
        if (storage[0]!=guard || storage[9]!=guard) return 2;
        unsigned long words[7];
        memcpy(words,&result->TimeStamp,sizeof words);
        for (int j=0; j<7; ++j) {
#ifdef FABLE_TEST_LINK_DATE
            if (words[j]!=0) return 3;
#else
            if (words[j]!=date_word+j) return 3;
#endif
        }
#ifndef FABLE_TEST_LINK_DATE
        if (invoked!=i+1) return 4;
#endif
        result->~Entry();
    }
    puts("00a606c0_TEST PASS 4096 cases");
    return 0;
}
