#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include "engine/CCountedPointer.h"
class CBankFileAsyncData;
typedef CCountedPointer<CBankFileAsyncData> Read;
class CBankFileAsync {
public:
    void DiscardAsyncData(Read&);
};
class CBankFileAsyncData {
public:
    unsigned char prefix[40];
    CBankFileAsync* bank;
    static void __fastcall DiscardAsyncData(Read&);
};
static int calls, errors;
static Read* expected;
inline void CBankFileAsync::DiscardAsyncData(Read& read)
{
    if (&read!=expected || this!=read.Data->bank) ++errors;
    ++calls;
    read.Data=0;
}
int main()
{
    CBankFileAsync banks[17];
    CBankFileAsyncData data;
    Read read;
    expected=&read;
    data.bank=banks;
    read.Data=&data;
    banks[0].DiscardAsyncData(read);
    for(int n=0;n<16384;++n) {
        data.bank=&banks[n%17];
        read.Data=(n&1)?&data:0;
        CBankFileAsyncData::DiscardAsyncData(read);
        if(read.Data || read.Info || errors || calls!=1+(n+1)/2) return 1;
    }
    puts("009d68a0_TEST PASS 16384 null and bank dispatch cases");
    return 0;
}
