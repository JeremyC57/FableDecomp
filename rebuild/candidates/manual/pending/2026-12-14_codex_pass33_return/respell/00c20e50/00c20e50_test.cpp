#include "rebuild_abi.h"
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
FABLE_STATIC_ASSERT(offsetof(CSoundEvent,Dirty)==0xa8);
FABLE_STATIC_ASSERT(offsetof(CSoundEvent,State)==0xac);
#include <stdio.h>
#include <assert.h>
#include <string.h>
union Image { long align; unsigned char data[sizeof(CSoundEvent)]; };
static CSoundEvent* event;
static int changed, visits;
static unsigned short expected;
static const CSoundPosition* argument;
void CSoundEvent::CheckState(long state)
{
    assert(visits==0 && this==event && state==-1 && State==expected);
    visits=1;
}
int CQuadHolder::Set3DPosition(const CSoundPosition& value)
{
    assert(visits==1 && this==&event->PositionHolder && &value==argument);
    visits=2;
    return changed;
}
int main()
{
    Image storage;
    event=reinterpret_cast<CSoundEvent*>(storage.data);
    for (unsigned i=0; i<65536; ++i) {
        memset(&storage, i, sizeof(storage));
        expected=event->State=(unsigned short)i;
        event->Dirty=(i*0x10001u)^0x3579adbc;
        visits=0;
        changed=(i&8) ? 1 : (i&16) ? 0 : -1;
        CSoundPosition& position = event->PositionHolder.Value;
        position.Position.X = float(i);
        position.Position.Y = -float(i);
        position.Position.Z = .5f;
        position.Relative = (i&1)!=0;
        argument = &position;
        Image copy=storage;
        CSoundEvent* reference=reinterpret_cast<CSoundEvent*>(copy.data);
        if (changed) reference->Dirty |= 6;
        event->Set3DPosition(*argument);
        assert(visits==2 && memcmp(&copy,&storage,sizeof(storage))==0);
    }
    puts("00c20e50_TEST PASS");
    return 0;
}
