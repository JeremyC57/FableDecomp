#define FABLE_RETAIL_AMBIENT_HANDLE_GAIN_PASS33
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CAmbientEvent.h"

FABLE_STATIC_ASSERT(offsetof(CPKVoiceHandle,Random)==8);
FABLE_STATIC_ASSERT(offsetof(CPKVoiceHandle,Handle)==12);
FABLE_STATIC_ASSERT(sizeof(CPKVoiceHandle)==16);

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
template<class T> union Storage {
    double align;
    unsigned char image[sizeof(T)];
    T* clear() { memset(image,0,sizeof image); return reinterpret_cast<T*>(image); }
};
static CPKVoiceHandle* current;
static CAmbientEmitter* source;
static unsigned reads,levels,requests,gains;
static float expected,volume;
struct GainObserver {
    virtual void s00(){abort();} virtual void s01(){abort();} virtual void s02(){abort();}
    virtual void s03(){abort();} virtual void s04(){abort();} virtual void s05(){abort();}
    virtual void s06(){abort();} virtual void s07(){abort();} virtual void s08(){abort();}
    virtual void s09(){abort();} virtual void s10(){abort();} virtual void s11(){abort();}
    virtual void s12(){abort();} virtual void s13(){abort();} virtual void s14(){abort();}
    virtual void s15(){abort();} virtual void s16(){abort();} virtual void s17(){abort();}
    virtual void s18(){abort();} virtual void s19(){abort();} virtual void s20(){abort();}
    virtual void s21(){abort();} virtual void s22(){abort();} virtual void s23(){abort();}
    virtual void s24(){abort();}
    virtual void EventSetGain(unsigned int id,float gain) {
        assert(id==unsigned(current->Handle) && expected==gain && requests==1);
        ++gains;
    }
};
static GainObserver manager;
#ifndef REAL_LEVEL
inline float CAmbientCube::GetLevel() const {
    assert(this==&source->Zone->Cube && reads==1 && !requests && !current->Random);
    ++levels;
    return m_level.m_value;
}
#endif
inline float CAmbientEmitter::GetVolume() const {
    assert(this==source && !requests); ++reads; return volume;
}
inline CSoundEventManager* CPKVoiceHandle::GetEventManager(CAmbientEmitter* emitter) {
    assert(this==current && source==emitter && reads==1);
    ++requests;
    return reinterpret_cast<CSoundEventManager*>(&manager);
}
template<class T> static void retain(T p){assert(p!=0);}
int main() {
    Storage<CAmbientEmitter> a; Storage<CAmbientZone> b; CPKVoiceHandle handle;
    current=&handle; source=a.clear(); source->Zone=b.clear();
    retain(&CAmbientEmitter::GetVolume);
    retain(&CAmbientCube::GetLevel);
    retain(&CPKVoiceHandle::GetEventManager);
    for(unsigned i=0;i<65536;++i) {
        reads=levels=requests=gains=0;
        handle.Handle=(i&2) ? -long(i) : long(i);
        handle.Random=(i&1)!=0;
        volume=float(int(i%65)-32)*.125f;
        source->Zone->Cube.m_level.m_value=float(i%31)*.25f;
        expected=handle.Random ? volume : volume*source->Zone->Cube.m_level.m_value;
        handle.UpdateScaledParameter(source);
        unsigned active=(i&2)?0:1;
        assert(reads==active && requests==active && gains==active);
#ifndef REAL_LEVEL
        assert(levels==(handle.Random ? 0 : active));
#endif
    }
    puts("00c61f60_TEST PASS 65536 cases");
    return 0;
}
