#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "rebuild_abi.h"
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"

int main()
{
    union Image { unsigned long align; unsigned char bytes[sizeof(CQuadHolder)]; } image;
    for (unsigned i=0;i<8192;++i) {
        memset(image.bytes,i,sizeof(image.bytes));
        CQuadHolder* h=reinterpret_cast<CQuadHolder*>(image.bytes);
        h->m_userPitch=float(int(i)-4096)*0.25f;
        float value=(i&1)?h->m_userPitch:h->m_userPitch+0.125f;
        if (!i) { h->m_userPitch=-0.0f; value=0.0f; }
        const bool changed=h->m_userPitch!=value;
        Image expected=image;
        if (changed) reinterpret_cast<CQuadHolder*>(expected.bytes)->m_userPitch=value;
        assert(h->SetUserPitch(value)==int(changed));
        assert(h->SetUserPitch(value)==0);
        assert(!memcmp(&image,&expected,sizeof(image)));
    }
    puts("00c344d0_TEST PASS 8192 scalar changes and repeats");
    return 0;
}
