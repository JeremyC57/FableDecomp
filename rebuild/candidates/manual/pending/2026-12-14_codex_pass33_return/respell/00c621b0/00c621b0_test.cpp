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

class CHandleTable { public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021();
    virtual void Release(long handle);                  // slot 22 (+0x58)
    virtual void v023(); virtual void v024();
    virtual void SetVolume(long handle, float volume);  // slot 25 (+0x64)
    virtual void v026();
    virtual void SetPosition(long handle, const C3DVector* position);   // slot 27 (+0x6C)
};
struct SContext_00c62500;
struct CHandleOwner_00c62180 {
    unsigned char _pad[0x4];
    long          m_handle;                             // +0x4
    void ReleaseHandle(SContext_00c62500* context);     // 0x00C62180
};
struct CAmbientOwner_00c62530 {
    unsigned char _pad[0xc];
    long      m_id;                                     // +0x0c
    unsigned char _pad10[4];
    C3DVector m_position;                               // +0x14
};
class CAmbientSource {
public:
    CAmbientOwner_00c62530*  m_pOwner;                  // +0x00
    CAmbientDef* m_pLayer;                  // +0x04
    float GetVolume();                                  // 0x00C46F40
};
class CAmbientChannel {
public:
    unsigned long m_soundId;                            // +0x00
    long          m_handle;                             // +0x04 (-1: not playing)
    CHandleTable* GetHandleTable(CAmbientSource* source);   // 0x00C62150
    void Update(CAmbientSource* source);
};


#include <stdio.h>
#include <string.h>
static unsigned errors;
static void checkAt(bool ok,int line){if(!ok && ++errors<10)printf("line %d\n",line);}
#define check(x) checkAt((x),__LINE__)
template<class T> void require(T t){check(t!=0);}
template<class T> union Image {
    double align;
    unsigned char raw[sizeof(T)];
    T* reset() {memset(raw,0,sizeof(raw));return reinterpret_cast<T*>(raw);}
};

static CAmbientSource* source;
static float volume;
static long sound;
static bool sphere;
static C3DVector expected;
static unsigned uses,plays,patches,scales,stops,moves,levels,queries,loopUpdates;
static void position(const C3DVector& v){
    check(v.X==expected.X && v.Y==expected.Y && v.Z==expected.Z);
}
inline CSoundPlayParameters::CSoundPlayParameters(){}
inline CSoundPlayParameterOverride::CSoundPlayParameterOverride()
    : WhichParams(0),WhichGainSendFaders(0),WhichPitchSendFaders(0) {}
inline CSoundPosition::CSoundPosition():Relative(true){}
inline float CAmbientSource::GetVolume(){check(this==source); ++uses; return volume;}
inline void CPKVoiceParams::SetScale(float f){ ++scales; check(f==1.0f); }
inline CPKVoiceParams& CAmbientDef::ApplyTo(CPKVoiceParams& p,bool alt,bool range){
    check(this==source->m_pLayer && alt==sphere && range && scales==1);
    check(p.Overrides.WhichParams==0x20);
    check(p.EmitterId==source->m_pOwner->m_id && p.Gain==volume && p.Is3D==1);
    ++patches; return p;
}
inline long CSoundEventManager::Play(long id,long flags,const CPKVoiceParams* p){
    check(flags==0 && id==sound && patches==1 && p->Gain==volume && !p->Position.Relative);
    position(p->Position.Position);
    ++plays;
    return 882;
}

static CHandleTable* handles;
inline void CHandleOwner_00c62180::ReleaseHandle(SContext_00c62500* context){
    check((void*)source==(void*)context); ++stops;
}
inline CHandleTable* CAmbientChannel::GetHandleTable(CAmbientSource* s){
    ++queries;check(s==source);return handles;
}
inline void CSoundPlayParameterOverride::SetLoopCount(int value){
    ++loopUpdates;check(value==-1 && !WhichParams && scales==1);
    WhichParams |= 0x20;
}
void CHandleTable::v000(){check(false);}
void CHandleTable::v001(){check(false);}
void CHandleTable::v002(){check(false);}
void CHandleTable::v003(){check(false);}
void CHandleTable::v004(){check(false);}
void CHandleTable::v005(){check(false);}
void CHandleTable::v006(){check(false);}
void CHandleTable::v007(){check(false);}
void CHandleTable::v008(){check(false);}
void CHandleTable::v009(){check(false);}
void CHandleTable::v010(){check(false);}
void CHandleTable::v011(){check(false);}
void CHandleTable::v012(){check(false);}
void CHandleTable::v013(){check(false);}
void CHandleTable::v014(){check(false);}
void CHandleTable::v015(){check(false);}
void CHandleTable::v016(){check(false);}
void CHandleTable::v017(){check(false);}
void CHandleTable::v018(){check(false);}
void CHandleTable::v019(){check(false);}
void CHandleTable::v020(){check(false);}
void CHandleTable::v021(){check(false);}
void CHandleTable::v023(){check(false);}
void CHandleTable::v024(){check(false);}
void CHandleTable::v026(){check(false);}

static long prior;
void CHandleTable::Release(long){check(false);}
void CHandleTable::SetPosition(long h,const C3DVector* p){check(h==prior);position(*p);++moves;}
void CHandleTable::SetVolume(long h,float v){check(h==prior && v==volume && moves==1);++levels;}
int main(){
    require(&CHandleOwner_00c62180::ReleaseHandle); require(&CAmbientChannel::GetHandleTable);
    require(&CSoundPlayParameterOverride::SetLoopCount);
    CHandleTable table;
    handles=&table;

    require(&CAmbientSource::GetVolume); require(&CPKVoiceParams::SetScale);
    require(&CAmbientDef::ApplyTo); require(&CSoundEventManager::Play);
    CSoundPlayParameterOverride initial; CSoundPosition positionProbe;
    CAmbientSource current;
    source=&current;
    CAmbientOwner_00c62530 owner;
    CAmbientDef layer;
    source->m_pOwner=&owner;
    source->m_pLayer=&layer;
    for(unsigned i=0;i<4096;++i){
        owner.m_id=i+25;
        owner.m_position.X=(float)i; owner.m_position.Y=0.5f; owner.m_position.Z=2.0f;
        expected=owner.m_position;
        plays=patches=scales=uses=stops=moves=levels=queries=loopUpdates=0;
        volume=((int)(i%7)-2)*0.25f;

        CAmbientChannel channel;
        channel.m_soundId=sound=i+197;
        channel.m_handle=prior=(int)(i%5)-2;
        channel.Update(source);
        unsigned play=volume>0 && prior<0, update=volume>0 && prior>=0;
        check(uses==1 && stops==unsigned(volume<=0) && plays==play && levels==update && moves==update);
        check(queries==(play?1:update?2:0) && patches==play && loopUpdates==play && scales==play);
        check(channel.m_handle==(play?882:prior));
    }

    if(errors){printf("%u errors\n",errors);return 1;}
    puts("00c621b0_TEST PASS");
    return 0;
}
