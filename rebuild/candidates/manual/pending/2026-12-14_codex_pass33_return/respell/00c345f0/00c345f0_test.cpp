#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#include "libpk/CSoundPosition.h"
#include <stddef.h>
FABLE_STATIC_ASSERT(offsetof(CQuadHolder,m_pan)==0x28);
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
template<class T> void keep(T p) { if (!p) abort(); }
int main()
{
    unsigned long image[sizeof(CQuadHolder)/4];
    CQuadHolder* holder=reinterpret_cast<CQuadHolder*>(image);
    for (long i=-2048;i<2048;++i) {
        float value=float(i)/1024.f;
        holder->m_pan=value;
        assert(holder->GetPan()==value);
    }
    puts("00c345f0_TEST PASS");
    return 0;
}
