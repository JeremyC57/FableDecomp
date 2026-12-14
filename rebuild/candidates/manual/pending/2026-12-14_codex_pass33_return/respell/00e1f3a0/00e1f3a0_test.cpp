#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <new>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/NScript_CQR_EscortTraderScript.h"


typedef NScript::CQR_EscortTraderScript Quest;
namespace {
union Image { double align; unsigned char bytes[sizeof(Quest)]; } image;
Quest* owner=reinterpret_cast<Quest*>(image.bytes);
void* slots[656];
struct Game { void** table; } game={slots};
unsigned char state[64];
int polls,cancel,frames;
void init(int at) {
    memset(image.bytes,0,sizeof(image.bytes));
    owner->Game=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    *reinterpret_cast<void**>(image.bytes+0x2c)=state;
    polls=frames=0; cancel=at; state[5]=(at==1);
}
}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating() {
    assert((void*)this==owner && ++polls<100);
    return polls==cancel;
}
#endif

static int departure;
static void FABLE_FASTCALL nextFrame(Game* self,void*) {
    assert(self==&game && ++frames<=departure);
    owner->TraderDeparted=frames==departure;
    state[5]=(frames==cancel);
}
int main() {
    slots[7]=(void*)nextFrame;
    init(0);
    assert(!owner->IsActiveThreadTerminating());
    int runs=0;
    for(departure=0;departure<64;++departure)
    for(int stop=0;stop<=departure+1;++stop) {
        init(stop);
        owner->TraderDeparted=departure==0;
        owner->EscortTrader();
        assert(frames==(stop && stop<departure ? stop : departure));
        assert(owner->TraderDeparted==(frames==departure));
#ifndef FABLE_TEST_WITH_THREAD_OWNER
        assert(polls==(stop ? stop : departure+1));
#endif
        ++runs;
    }
    printf("00e1f3a0_TEST PASS %d departure and cancellation cases\n",runs);
    return 0;
}
