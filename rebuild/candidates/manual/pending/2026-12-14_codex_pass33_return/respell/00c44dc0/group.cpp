#define FABLE_RETAIL_VOICE_PARAMS_CALLED_PASS33
#include <stdio.h>
#include <string.h>
#include <math.h>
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

#include <new>
#include <stdlib.h>
inline void CGridCursorItems::Slot0() {}
inline void CGridCursorItems::Slot1() {}
inline void CGridCursorItems::Slot2() {}
inline void CGridCursorItems::Slot3() {}
inline void CGridCursorItems::Slot4() {}
inline void CGridCursorItems::Slot5() {}
inline void CGridCursorItems::Slot6() {}
inline void CGridCursorItems::Slot7() {}
inline void CGridCursorItems::Slot8() {}
inline void CGridCursorItems::Slot9() {}
inline void CGridCursorItems::ForEach(CGridCursorVisitor*) {}


static unsigned long checks, errors, plays, callbackCount;
static unsigned long sample, randomCalls;
static CAmbientEmitter* currentEmitter;
static CAmbientEvent* currentEvent;
static CSequenceItem region;
static float expectedVolume, expectedZ, expectedX, expectedY;
static CSoundEventManager* expectedManager;
static int values[4];
static void checkAt(bool condition, int line) {
    ++checks;
    if (!condition) {
        if (errors < 6) printf("case %lu check %lu line %d\n", sample, checks,line);
        ++errors;
    }
}
#define check(value) checkAt((value), __LINE__)
static int __cdecl controlledRandom() {
    check(randomCalls < 4);
    return values[randomCalls++ & 3];
}
extern "C" int (__cdecl* _imp__rand)() = controlledRandom;
float g_defaultRangeMin=1.0f, g_defaultRangeMax=30.0f;
inline CAmbientCube::CAmbientCube(float) {}
inline unsigned long CPKArray::GetCapacity() const { return Capacity; }
inline unsigned long CPKArray::GetCount() const { return Count; }
inline unsigned long CPKArray::GetRandom() {
    check(this == &currentEmitter->Cells);
    return sample & 15;
}
inline CSequenceItem* CAmbientScene::Lookup(unsigned long item) {
    check(this == currentEmitter->Zone->Scene && item == (sample & 15));
    return &region;
}
inline float CAmbientEmitter::GetVolume() const {
    check(this == currentEmitter);
    return expectedVolume;
}
inline float CFloatPair::GetX() const { return X; }
class Probe : public CGridHeightProvider {
public:
    float GetHeight(CGridCellKey key) {
        ++callbackCount;
        check(key.X==region.Offset.X+currentEmitter->Zone->Scene->Grid.CellOrigin.Coordinates.X);
        check(key.Y==region.Offset.Y+currentEmitter->Zone->Scene->Grid.CellOrigin.Coordinates.Y);
        return (float)(sample % 19) - 9.25f;
    }
    long GetTrackId(CGridCellKey) { check(false); return 0; }
};
// Observe the direct dependencies. The flag merger is exercised in its own row.
static unsigned applications, requests;
#if defined(TEST_REAL_FADERS)
static const unsigned expectedPatches=0;
#elif defined(TEST_REAL_AMBIENT)
static const unsigned expectedPatches=4;
#else
static const unsigned expectedPatches=1;
#endif
inline CAmbientEvent::CAmbientEvent(void* definition, bool random)
    : SoundDefinition(definition), DueTime(0), Random(random), Handle(-1) {}
inline CSoundEventManager* CPKVoiceHandle::GetEventManager(CAmbientEmitter* emitter)
{
    check(this==currentEvent && emitter==currentEmitter);
    ++requests;
    return expectedManager;
}
inline float CFloatPair::GetY() const { return Y; }
inline C2DVector CVector3::GetXY() const
{
    check(this==&currentEmitter->Zone->Scene->Grid.CellOrigin);
    C2DVector pair;
    pair.X=Coordinates.X; pair.Y=Coordinates.Y;
    return pair;
}
inline void SPosition2D::Add(const CIndexedValue& p)
{
    check(X==region.Offset.X && Y==region.Offset.Y);
    X+=p.Coordinates.X;
    Y+=p.Coordinates.Y;
}
#ifndef TEST_REAL_AMBIENT
inline float CGridCursorWorld::GetTrackHeight(const CGridCellKey& p)
{
    check(this==currentEmitter->Zone->Scene->Grid.World);
    return Provider && !ProviderDisabled ? Provider->GetHeight(p) : 0.0f;
}
#endif
static unsigned initialiseStage,initialised;
static CSoundPlayParameters* setting;
void CSoundPlayParameters::SetGain(float f) {
    check(!initialiseStage && f==1.0f);
    ++initialiseStage;
    setting=this;
}
void CSoundPlayParameters::SetPitch(float f) { check(setting==this && ++initialiseStage==2 && f==1.0f); }
void CSoundPlayParameters::SetPitchVar(float f) { check(setting==this && ++initialiseStage==3 && !f); }
void CSoundPlayParameters::SetMinDist(float f) { check(setting==this && ++initialiseStage==4 && f==g_defaultRangeMin); }
void CSoundPlayParameters::SetMaxDist(float f) { check(setting==this && ++initialiseStage==5 && f==g_defaultRangeMax); }
void CSoundPlayParameters::SetProbability(float f) {
    check(setting==this && ++initialiseStage==6 && f==1.0f);
    initialiseStage=0;
    ++initialised;
}
inline void CPKVoiceParams::SetMinDistance(float x)
{
    check(x==currentEmitter->Zone->DistanceRange.X && Overrides.WhichParams==0);
    Overrides.WhichParams |= 4;
}
inline void CPKVoiceParams::SetMaxDistance(float x)
{
    check(x==currentEmitter->Zone->DistanceRange.Y && Overrides.WhichParams==4);
    Overrides.WhichParams |= 8;
}
inline void CPKVoiceParams::SetScale(float x)
{
    check(x==1.0f && Overrides.WhichParams==(currentEmitter->Zone->Scene->Grid.World->UseDistanceRange?12:0));
    Overrides.WhichParams |= 0x200;
}
#ifndef TEST_REAL_AMBIENT
inline CPKVoiceParams& CAmbientDef::ApplyTo(CPKVoiceParams& params, bool alternate, bool range)
{
    ++applications;
    check(this==currentEmitter->Definition && alternate && range);
    check(params.EmitterId==0x45 && params.Is3D==1 && (params.Overrides.WhichParams & 0x200)!=0);
    params.Unrecovered48=Parent->Parent->RangeStart;
    params.Unrecovered4c=Parent->Parent->RangeEnd;
    params.Overrides.WhichGainSendFaders=0x153;
    params.Overrides.WhichPitchSendFaders=0x72;
    return params;
}
#elif !defined(TEST_REAL_FADERS)
inline CPKVoiceParams& PKCFlagPatch::ApplyTo(CPKVoiceParams& params) const
{
    CAmbientDef* def=currentEmitter->Definition;
    PKCDeferredBank* bank=def->Parent->Parent;
    const PKCFlagPatch* order[]={&bank->BasePatch,&bank->AlternatePatch,&def->Parent->Patch,&def->Patch};
    check(applications<4 && this==order[applications]);
    check(params.EmitterId==0x45 && params.Is3D==1 && (params.Overrides.WhichParams & 0x200)!=0);
    if(++applications==4) {
        params.Overrides.WhichGainSendFaders=0x153;
        params.Overrides.WhichPitchSendFaders=0x72;
    }
    return params;
}
#endif
inline long CSoundEventManager::Play(long sound,long flags,const CPKVoiceParams* params) {
    ++plays;
    check(this==expectedManager && flags==0 && sound==(long)currentEvent->SoundDefinition);
    check(params->EmitterId==0x45 && params->Is3D==1);
    check(fabs(params->Gain - expectedVolume*(currentEvent->Random?1.0f:currentEmitter->Zone->Cube.m_level.m_value)) < 0.000001f);
    check(params->UserData==0 && params->Pitch==1.0f && params->Pan==0 && params->WhichCallbacks==0);
    check(fabs(params->Position.Position.X-expectedX)<0.0001);
    check(fabs(params->Position.Position.Y-expectedY)<0.0001);
    check(fabs(params->Position.Position.Z-expectedZ)<0.0001);
    check(!params->Position.Relative);
    PKCDeferredBank* bank=currentEmitter->Definition->Parent->Parent;
    check(params->Unrecovered48==bank->RangeStart && params->Unrecovered4c==bank->RangeEnd);
    unsigned long bits=currentEmitter->Zone->Scene->Grid.World->UseDistanceRange ? 0x20c : 0x200;
    check(params->Overrides.WhichParams==bits);
    check(params->Overrides.WhichGainSendFaders==0x153 && params->Overrides.WhichPitchSendFaders==0x72);
#ifdef TEST_REAL_FADERS
    check(params->Overrides.Params.GetGainSendFaders()==0x151);
    check(params->Overrides.Params.GetPitchSendFaders()==0x52);
#endif
    check(requests==1 && applications==expectedPatches);
    return 732;
}
union ManagerImage { unsigned long align; unsigned char bytes[sizeof(CSoundEventManager)]; };
template<class T> void require(T a) {check(a!=0);}
typedef CUnprovenListItem_012b4190 Item;
template<> void PKCTRList<CUnprovenListItem_012b4190>::ForEach(void*);
template<class T> inline void PKCTRList<T>::MorphToArray() { abort(); }
template<class T> inline void PKCTRList<T>::MorphToTree() { abort(); }
template<class T> inline T* PKCTRList<T>::Find(const T*) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Remove(T*) { abort(); }
template<class T> inline void PKCTRList<T>::Add(T*) { abort(); }

template<class T> inline T* PKCTRList<T>::GetFirst() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetLast() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetItemByIndex(long) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Reserve(long) { abort(); }
template<class T> inline long PKCTRList<T>::GetCount() { abort(); return 0; }

struct TestList : PKCTRList<Item> {
    explicit TestList(PKCContainer_00c17b70* impl) : PKCTRList<Item>(impl) {}
    virtual int IsEqual(const void*,const void*) const { abort(); return 0; }
    virtual int IsLess(const void*,const void*) const { abort(); return 0; }
    virtual int IsKeyEqual(const void*,const void*) const { abort(); return 0; }
    virtual int IsKeyLess(const void*,const void*) const { abort(); return 0; }
};


static unsigned calls;

inline int PKCContainer_00c17b70::IsArray() { abort(); return 0; }
inline int PKCContainer_00c17b70::IsTree() { abort(); return 0; }
inline void PKCContainer_00c17b70::MorphToArray(void*) { abort(); }
inline void PKCContainer_00c17b70::MorphToTree(void*) { abort(); }
inline void PKCContainer_00c17b70::Reserve(long) { abort(); }
inline void PKCContainer_00c17b70::Add(void*,void*) { abort(); }
inline void PKCContainer_00c17b70::Remove(void*,void*) { abort(); }
inline void* PKCContainer_00c17b70::Find(void*,const void*) { abort(); return 0; }
inline void* PKCContainer_00c17b70::FindByKey(void*,const void*) { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetItemByIndex(long) { abort(); return 0; }
inline long PKCContainer_00c17b70::GetCount() { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetFirst() { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetLast() { abort(); return 0; }

static Item targets[8];
static unsigned gainReads;
static float pendingLevel;
static CAudioParamBlock* gainOwner;
float CAudioParamBlock::GetGain(float value, unsigned short flags) const
{
    check(this==gainOwner && value==expectedVolume && flags==65535);
    ++gainReads;
    return value*.5f+2.f;
}
void PKCContainer_00c17b70::ForEach(void* param)
{
    CParam_012b4250* adapter=static_cast<CParam_012b4250*>(param);
    CAmbientVolumeVisitor* visitor=static_cast<CAmbientVolumeVisitor*>(adapter->m_value);
    check(visitor->Volume==pendingLevel);
    ++calls;
    for (unsigned i=0;i<sample%9;++i) {
        Item* target=targets+i;
        CVtable_012b1c90* base=adapter;
        base->Visit(&target);
    }
}
inline PKCContainer_00c17b70::~PKCContainer_00c17b70() {}

int main() {
    require(&CPKArray::GetCapacity);
    require(&CPKArray::GetCount);
    require(&CPKArray::GetRandom);
    require(&CAmbientScene::Lookup);
    require(&CAmbientEmitter::GetVolume);
    require(&CFloatPair::GetX);
    require(&CFloatPair::GetY);
    require(&CAmbientCube::GetLevel);
    require(&CPKVoiceHandle::GetEventManager);
    require(&SPosition2D::Add);
    require(&CVector3::GetXY);
    require(&CGridCursorWorld::GetTrackHeight);
    require(&CPKVoiceParams::SetMinDistance);
    require(&CPKVoiceParams::SetMaxDistance);
    require(&CPKVoiceParams::SetScale);
    require(&CAmbientDef::ApplyTo);
#ifdef TEST_REAL_AMBIENT
    require(&PKCFlagPatch::ApplyTo);
#endif
    require(&CSoundEventManager::Play);
    CPKVoiceParams fresh;
    check(initialised==1 && !initialiseStage);
    check(fresh.EmitterId==0 && fresh.Overrides.WhichParams==0 && fresh.Gain==1.0f);
    Probe provider;
    ManagerImage manager;
    CAmbientScene scene;
    CAmbientZone zone = { &scene, {0}, {0,0}, {0}, {0,0}, CAmbientCube(0), 1.0f };
    unsigned long source[sizeof(CAmbientEmitter)/4]={0};
    CAmbientEmitter& emitter=*reinterpret_cast<CAmbientEmitter*>(source);
    PKCContainer_00c17b70 collection;
    new (&emitter.Channels) TestList(&collection);
    unsigned long gainImage[sizeof(CAudioParamBlock)/4]={0};
    gainOwner=reinterpret_cast<CAudioParamBlock*>(gainImage);
    CAmbientDef definition;
    CAmbientBankLayer layer;
    PKCDeferredBank bank;
    CGridCursorWorld world;
    CGridListenerHolder device;
    CGridListenerLink system;
    expectedManager=reinterpret_cast<CSoundEventManager*>(manager.bytes);
    world.Link=&system; system.Holder=&device;
    device.GainBlock=gainOwner;
    device.Listener=reinterpret_cast<CGridListener*>(manager.bytes);
    emitter.Zone=&zone; emitter.Definition=&definition; definition.Parent=&layer; layer.Parent=&bank;
    scene.Grid.World=&world;
#ifdef TEST_REAL_FADERS
    PKCFlagPatch* patches[]={&bank.BasePatch,&bank.AlternatePatch,&layer.Patch,&definition.Patch};
    unsigned short gain[]={0x100,0x40,0x10,3},pitch[]={0x40,0x20,0x10,2};
    for(unsigned k=0;k<4;++k) {
        patches[k]->GainMask=gain[k]; patches[k]->GainValue=gain[k]&0x151;
        patches[k]->PitchMask=pitch[k]; patches[k]->PitchValue=pitch[k]&0x52;
    }
    bank.NormalPatch.GainMask=bank.NormalPatch.PitchMask=0xffff;
    bank.NormalPatch.GainValue=bank.NormalPatch.PitchValue=0xffff;
#endif
    currentEmitter=&emitter;
    for (sample=0;sample<4096;++sample) {
        CAmbientEvent event(&bank,(sample & 1)!=0);
        currentEvent=&event;
        emitter.Cells.Count=(sample&2)?4:0; emitter.Cells.Capacity=(sample&4)?8:4;
        expectedVolume=(sample&8)?((sample&16)?1.25f:0.01f):((sample&16)?-1.0f:0.0f);
        zone.Cube.m_level.m_bAngle=false; zone.Cube.m_level.m_value=(sample%7)*0.25f;
        zone.DistanceRange.X=2;zone.DistanceRange.Y=7;
        zone.HeightRange.X=(sample%17)-8.0f;zone.HeightRange.Y=(sample%29)-14.0f;
        region.Offset.X=(sample%13)-3.25f;region.Offset.Y=(sample%23)-7.5f;
        scene.Grid.CellOrigin.Coordinates.X=(sample%7)-3.0f;scene.Grid.CellOrigin.Coordinates.Y=(sample%9)-4.0f;
        scene.Grid.CellSize=(sample%11)*1.25f;
        world.Provider=(sample&32)?&provider:0;world.ProviderDisabled=(sample&64)!=0;world.UseDistanceRange=(sample&128)!=0;
        world.Disabled=(sample&256)!=0;
        bank.RangeStart=(long)(0x7f000100u+sample);bank.RangeEnd=-(long)sample-100;
        applications=requests=0;
        values[0]=(sample&512)?32767:(sample&1024)?16384:0;
        values[1]=(sample&2048)?127:224;
        values[2]=(sample*53)%32768;values[3]=(sample*97)%32768;
        unsigned int start=event.Random?1:0;
        float unit=1.0f/32767.0f;
        expectedX=region.Offset.X+scene.Grid.CellOrigin.Coordinates.X+scene.Grid.CellSize*(values[start]*unit);
        expectedY=region.Offset.Y+scene.Grid.CellOrigin.Coordinates.Y+scene.Grid.CellSize*(values[start+1]*unit);
        bool height=world.Provider && !world.ProviderDisabled;
        expectedZ=(height?float(sample%19)-9.25f:0.0f) + zone.HeightRange.X
                  + (zone.HeightRange.Y-zone.HeightRange.X)*(values[start+2]*unit);
        bool gated=event.Random && (unsigned long)((double)(emitter.Cells.Capacity*values[0])*unit)>=emitter.Cells.Count;
        bool play=emitter.Cells.Count && !gated && expectedVolume>0;
        randomCalls=plays=callbackCount=0;
        unsigned countBefore=initialised;
        event.Trigger(&emitter);
        check(!initialiseStage && initialised==countBefore+unsigned(play));
        float expected[8];
        pendingLevel=(expectedVolume*.5f+2.f)*zone.Cube.m_level.m_value;
        for (unsigned j=0;j<8;++j) {
            targets[j].Peak=float(int(j)-2);
            expected[j]=(j<sample%9 && targets[j].Peak<pendingLevel) ? pendingLevel : targets[j].Peak;
        }
        emitter.UpdateVolume();
        check(gainReads==sample+1 && calls==sample+1);
        for (unsigned j=0;j<8;++j) check(targets[j].Peak==expected[j]);
        check(applications==plays*expectedPatches && requests==plays);
        check(plays==(play?1u:0u) && callbackCount==unsigned(play && height));
        check(randomCalls==unsigned((emitter.Cells.Count && event.Random)?1:0)+(play?3:0));
        check(event.DueTime==0 && event.Handle==-1);
    }
    printf("4096 ambient event paths, %lu checks, %lu failures\n",checks,errors);
    if (!errors) puts("00c61d10_TEST PASS");
    return errors!=0;
}
