#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include <stdio.h>
#include <string.h>
#include <new>

long CCharString::NoStrings=0;
class StringCounter : public CCharString {
public:
    static long live() { return NoStrings; }
};

int main()
{
    union { long alignment; unsigned char data[sizeof(CCharStringData)]; } block;
    memset(&block,0,sizeof(block));
    long owners=3;
    memcpy(block.data+13,&owners,4);
    void* source=&block;
    void* destination=0;
    CCharString* copy=new (&destination) CCharString(*reinterpret_cast<const CCharString*>(&source));
    memcpy(&owners,block.data+13,4);
    if (reinterpret_cast<void*>(copy)!=&destination || destination!=&block || owners!=4 ||
        StringCounter::live()!=1) return 1;
    void* empty=0;
    void* empty_copy=&block;
    new (&empty_copy) CCharString(*reinterpret_cast<const CCharString*>(&empty));
    if(empty_copy || owners!=4 || StringCounter::live()!=2) return 2;
    puts("COPY_OK_MARKER"); return 0;
}
