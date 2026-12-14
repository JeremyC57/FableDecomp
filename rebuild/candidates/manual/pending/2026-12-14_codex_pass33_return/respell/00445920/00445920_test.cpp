#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <stddef.h>
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
#include "engine/CGamePlayerInterface.h"

#ifdef FABLE_TEST_EVENT_CHAIN
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CINPUTPROCESSGAMEBASE_GETMOUSEWHEELMOVEMENT
#include "engine/CInputProcessGameBase.h"
#else
static const CInputEvent* expectedEvent;
static unsigned reads;
float CInputEvent::GetMouseWheelMovement() const
{
    assert(this==expectedEvent);
    ++reads;
    return Data.MouseMovement.Z;
}
#endif
int main()
{
    unsigned long player[sizeof(CGamePlayerInterface)/4+1]={0};
    const CGamePlayerInterface& receiver=*reinterpret_cast<const CGamePlayerInterface*>(player);
#ifdef FABLE_TEST_EVENT_CHAIN
    unsigned long process[16]={0};
    process[9]=reinterpret_cast<unsigned long>(player);
    const CInputProcessGameBase& input=*reinterpret_cast<const CInputProcessGameBase*>(process);
#endif
    union { unsigned long align; unsigned char bytes[sizeof(CInputEvent)]; } storage;
    unsigned char original[sizeof(CInputEvent)];
    for (unsigned k=0;k<8192;++k) {
        memset(storage.bytes,k&255,sizeof(storage.bytes));
        float wheel=(int(k)-4096)*0.03125f;
        memcpy(storage.bytes+20,&wheel,sizeof(wheel));
        memcpy(original,storage.bytes,sizeof(storage.bytes));
        const CInputEvent& event=*reinterpret_cast<const CInputEvent*>(storage.bytes);
#ifndef FABLE_TEST_EVENT_CHAIN
        expectedEvent=&event;
        reads=0;
#endif
        assert(receiver.GetMouseWheelMovement(event)==wheel);
#ifdef FABLE_TEST_EVENT_CHAIN
        assert(input.GetMouseWheelMovement(event)==wheel);
#else
        assert(reads==1);
#endif
        assert(!memcmp(storage.bytes,original,sizeof(original)));
    }
    puts("00445920_TEST PASS 8192 mouse wheel events");
    return 0;
}
