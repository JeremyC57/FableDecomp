#define FABLE_RETAIL_AMBIENT_VOLUME_DTOR_DECL   // the destructor comes from the object of the row
#define FABLE_RETAIL_AMBIENT_VOLUME_PASS33
#define FABLE_RETAIL_AMBIENT_VISITORS_PASS33
#define FABLE_RETAIL_AMBIENT_GAIN_PASS33
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CAmbientEvent.h"
#include "libpk/CAudioParamBlock.h"
FABLE_STATIC_ASSERT(offsetof(CAmbientEmitter,Channels)==0x50);
FABLE_STATIC_ASSERT(sizeof(CAmbientVolumeVisitor)==8);
FABLE_STATIC_ASSERT(offsetof(CUnprovenListItem_012b4190,Peak)==12);

#include <assert.h>
#include <stdio.h>
#include <new>
#include <stdlib.h>
#include <string.h>
template<class T> union Storage {
    double align;
    unsigned char bytes[sizeof(T)];
    T* reset() { memset(bytes,0,sizeof(bytes)); return reinterpret_cast<T*>(bytes); }
};
typedef CUnprovenListItem_012b4190 Item;

static unsigned next;
static float gain,level;
static CAmbientEmitter* emitter;
static unsigned count;
float CAmbientCube::GetLevel() const {
    assert(next==0 && this==&emitter->Zone->Cube);
    next=1; return level;
}
float CAmbientEmitter::GetAdjustedVolume() {
    assert(next==1 && this==emitter);
    next=2; return gain;
}
CAmbientVolumeVisitor::CAmbientVolumeVisitor(float volume) : Volume(volume) {
    assert(next==2 && Volume==gain*level);
    next=3;
}
void CAmbientVolumeVisitor::Visit(Item*) { abort(); }

struct Channels {
    virtual void invalid0() { abort(); }
    virtual void invalid1() { abort(); }
    virtual void invalid2() { abort(); }
    virtual void invalid3() { abort(); }
    virtual void invalid4() { abort(); }
    virtual void invalid5() { abort(); }
    virtual void invalid6() { abort(); }
    virtual void invalid7() { abort(); }
    virtual void invalid8() { abort(); }
    virtual void invalid9() { abort(); }

    virtual void each(void* value) {
        assert(this==reinterpret_cast<Channels*>(&emitter->Channels) && next==3);
        CAmbientVolumeVisitor* visitor=static_cast<CAmbientVolumeVisitor*>(value);
        assert(visitor->Volume==gain*level);
        ++count;
        next=4;
    }
};
int main() {
    Storage<CAmbientEmitter> e;
    Storage<CAmbientZone> z;
    emitter=e.reset();
    emitter->Zone=z.reset();
    new(&emitter->Channels) Channels;
    for(unsigned n=0;n<65536;++n) {
        next=0; gain=(int(n)-32768)*.125f; level=(int(n%19)-9)*.5f;
        emitter->UpdateVolume();
        assert(next==4 && count==n+1);
    }
    puts("00c44dc0_TEST PASS");
    return 0;
}
