#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#include "libpk/CSoundSystem.h"
#include "libpk/CSoundPosition.h"
FABLE_STATIC_ASSERT(offsetof(CSoundSystem,Params)==0x34);
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,Owner)==4);
FABLE_STATIC_ASSERT(offsetof(CQuadHolder,Reserved3e)==0x3e);
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
template<class T> void keep(T p) { if (!p) abort(); }
static CAudioParamBlock* params;
static float product;
static unsigned expected,called;
inline float CAudioParamBlock::GetPitch(float value,unsigned short mask) const
{
    assert(this==params && value==product && mask==expected);
    ++called;
    return value-.25f;
}
int main()
{
    keep(&CAudioParamBlock::GetPitch);
    unsigned long systemImage[sizeof(CSoundSystem)/4];
    unsigned long ownerImage[sizeof(CSoundEventManager)/4];
    unsigned long paramImage[sizeof(CAudioParamBlock)/4];
    unsigned long holderImage[sizeof(CQuadHolder)/4];
    params=reinterpret_cast<CAudioParamBlock*>(paramImage);
    CSoundEventManager* manager=reinterpret_cast<CSoundEventManager*>(ownerImage);
    manager->Owner=reinterpret_cast<CSoundSystem*>(systemImage);
    manager->Owner->Params=params;
    CQuadHolder* holder=reinterpret_cast<CQuadHolder*>(holderImage);
    for (expected=0;expected<65536;++expected) {
        holder->m_userPitch=float(long(expected%127)-63)/8.f;
        holder->m_basePitch=float(expected%17)/4.f;
        holder->Reserved3e=(unsigned short)expected;
        product=holder->m_userPitch*holder->m_basePitch;
        assert(holder->GetPitch(manager)==product-.25f && called==expected+1);
    }
    puts("00c34410_TEST PASS");
    return 0;
}
