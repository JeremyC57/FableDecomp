#define FABLE_RETAIL_AMBIENT_DISTANCE_PASS33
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
#include <math.h>
#pragma intrinsic(sin, cos, acos)

C3DVector __fastcall operator+(const C3DVector& a, const C3DVector& b);   // 0x00C257E0
class CUnprovenPackedParameterRange {
public:
    unsigned char UnprovenPrefix[16];
    unsigned short MinimumWord, MaximumWord;
    float GetMinimum() const;                           // 0x00C1BA60
    float GetMaximum() const;                           // 0x00C1BA70
};
struct CAmbientSoundDef_00c62530 {
    unsigned char _pad[8];
    CUnprovenPackedParameterRange Range;                // +0x08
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
class CHandleTable;
class CAmbientTrigger {
public:
    CAmbientSoundDef_00c62530* m_pSound;                // +0x00
    unsigned long m_time;                               // +0x04
    long          m_handle;                             // +0x08
    C3DVector     m_offset;                             // +0x0c
    CHandleTable* GetHandleTable(CAmbientSource* source);   // 0x00C62440
    void RemoveHandle(CAmbientSource* source);          // 0x00C62500
    void Play(CAmbientSource* source);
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
static unsigned uses,plays,patches,scales,stops,moves,levels,queries,filters;
static void position(const C3DVector& v){
    check(v.X==expected.X && v.Y==expected.Y && v.Z==expected.Z);
}
inline CMessageListOwner_00c203a0::CMessageListOwner_00c203a0(){}
inline CSoundPosition::CSoundPosition():Relative(true){}
inline float CAmbientSource::GetVolume(){check(this==source); ++uses; return volume;}
inline void CPKVoiceParams::SetScale(float f){ ++scales; check(f==1.0f); }
inline CPKVoiceParams& CAmbientDef::ApplyTo(CPKVoiceParams& p,bool alt,bool range){
    check(this==source->m_pLayer && alt==sphere && range && scales==1);
    check(p.EmitterId==source->m_pOwner->m_id && p.Gain==volume && p.Is3D==1);
    ++patches; return p;
}
inline long CSoundEventManager::Play(long id,long flags,const CPKVoiceParams* p){
    check(flags==0 && id==sound && patches==1 && p->Gain==volume && !p->Position.Relative);
    position(p->Position.Position);
    ++plays;
    return 882;
}

static unsigned draws,minimum,maximum,distances;
static float distance;
static int randomValue;
float g_scale_0129c81c=1.0f/32768.0f;
static int __cdecl controlledRandom(){ ++draws; return randomValue; }
extern "C" int (__cdecl* _imp__rand)()=controlledRandom;
inline void CAmbientTrigger::RemoveHandle(CAmbientSource* s){
    check(s==source && !uses); ++stops; m_handle=-1;
}
inline CHandleTable* CAmbientTrigger::GetHandleTable(CAmbientSource* s){
    check(s==source); ++queries; return (CHandleTable*)s;
}
inline float CUnprovenPackedParameterRange::GetMinimum() const {++minimum;return 8.0f;}
inline float CUnprovenPackedParameterRange::GetMaximum() const {++maximum;return 50.0f;}
inline float C3DVector::GetMagnitude() const {
    ++distances; distance=(float)sqrt(X*X+Y*Y+Z*Z);
    check(distance>=0 && distance<=8.01f);
    // The magnitude call is an external boundary. Use a precisely representable result
    // so the expected differences do not depend on x87 spill rounding.
    distance=(randomValue%103)*0.125f;
    return distance;
}
inline C3DVector __fastcall operator+(const C3DVector& a,const C3DVector& b){
    position(b);
    expected=C3DVector(a.X+b.X,a.Y+b.Y,a.Z+b.Z);
    return expected;
}
inline void CPKVoiceParams::SetMinDistance(float f){float expectedMin=8.0f-distance;check(f==expectedMin);++filters;}
inline void CPKVoiceParams::SetMaxDistance(float f){float expectedMax=50.0f-distance;check(f==expectedMax);++levels;}
int main(){
    require(&CAmbientTrigger::RemoveHandle); require(&CAmbientTrigger::GetHandleTable);
    require(&CUnprovenPackedParameterRange::GetMinimum); require(&CUnprovenPackedParameterRange::GetMaximum);
    require(&C3DVector::GetMagnitude);
    C3DVector (__fastcall* plus)(const C3DVector&,const C3DVector&)=&operator+;
    require(plus);
    require(&CPKVoiceParams::SetMinDistance); require(&CPKVoiceParams::SetMaxDistance);
    sphere=true;
    CAmbientSoundDef_00c62530 def; sound=(long)&def;

    require(&CAmbientSource::GetVolume); require(&CPKVoiceParams::SetScale);
    require(&CAmbientDef::ApplyTo); require(&CSoundEventManager::Play);
    CPKVoiceParams fresh;
    CAmbientSource current;
    source=&current;
    CAmbientOwner_00c62530 owner;
    CAmbientDef layer;
    source->m_pOwner=&owner;
    source->m_pLayer=&layer;
    for(unsigned i=0;i<4096;++i){
        owner.m_id=i+25;
        owner.m_position=C3DVector((float)i,0.5f,2.0f);
        expected=owner.m_position;
        plays=patches=scales=uses=stops=moves=levels=queries=filters=0;
        volume=((int)(i%7)-2)*0.25f;

        CAmbientTrigger tr; tr.m_handle=75; tr.m_pSound=&def;
        draws=minimum=maximum=distances=0;
        randomValue=i*8;
        tr.Play(source);
        unsigned play=volume>0;
        check(stops==1 && uses==1+play && plays==play && tr.m_handle==(play?882:-1));
        check(minimum==2*play && maximum==play && queries==play && patches==play);
        check(draws==3*play && filters==play && levels==play && distances==play && scales==play);
    }

    if(errors){printf("%u errors\n",errors);return 1;}
    puts("00c62530_TEST PASS");
    return 0;
}
