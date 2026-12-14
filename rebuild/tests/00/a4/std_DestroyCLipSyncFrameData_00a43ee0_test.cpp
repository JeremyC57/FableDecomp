#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#include "engine/CLipSyncFrameData.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <new>

namespace std {
template<> void FABLE_FASTCALL _Destroy(CLipSyncFrameData*);
}

namespace {
const void* expected[64];
unsigned live, destroyed, count;
void check(bool ok) { if (!ok) abort(); }
}
inline CCharString::CCharString() : PStringData(0) { ++live; }
inline CCharString::~CCharString()
{
    check(live && destroyed<count && this==expected[destroyed]);
    ++destroyed;
    --live;
}

struct PhonemeStorage { CLipSyncPhoneme *first, *last, *limit; };
struct GuardedFrame {
    unsigned long left;
    unsigned long storage[3];
    unsigned long right;
};
static void exercise(unsigned n, unsigned reserved)
{
    GuardedFrame frame;
    frame.left=0x1357;
    frame.right=0x2468;
    CLipSyncFrameData* data=new (frame.storage) CLipSyncFrameData;
    PhonemeStorage array = {0,0,0};
    count=n;
    destroyed=0;
    if (reserved) {
        array.first=static_cast<CLipSyncPhoneme*>(malloc(reserved*sizeof(CLipSyncPhoneme)));
        check(array.first!=0);
        array.last=array.first+n;
        array.limit=array.first+reserved;
        for (unsigned i=0; i<n; ++i) {
            new (array.first+i) CLipSyncPhoneme;
            expected[i]=array.first+i;
        }
    }
    memcpy(data,&array,sizeof(array));
    check(live==n && data->GetPhonemeCount()==n);
    std::_Destroy(data);
    check(!live && destroyed==n && frame.left==0x1357 && frame.right==0x2468);
}
int main()
{
    // Verify the phoneme's zero-offset string fixture before the array tests.
    {
        count=1;
        CCharString one;
        expected[0]=&one;
    }
    check(destroyed==1 && !live);
    for (unsigned n=0; n<=64; ++n)
        for (unsigned spare=0; spare<16; ++spare)
            exercise(n,n+spare);
    puts("00a43ee0_TEST PASS (1040 cases)");
    return 0;
}
