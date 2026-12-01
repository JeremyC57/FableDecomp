#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#ifndef _MSC_VER
#define __cdecl
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#define private public
// Leaf: ??0CEAXListener@@QAE@W4EAXVERSION@@@Z
// Flags:
// 00c604e0 CEAXListener::CEAXListener
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CEAXLISTENER_CREATE_PASS30
#include "engine/CEAXListener.h"

CEAXListener::CEAXListener(EAXVERSION eaxVersion)
{
    m_EAXVersion = eaxVersion;
    m_dwFlags = 0x2a8;
    m_dwFlags_Defer = 0;
    m_dwEAX3Changes = 0;
    m_dwEAX3Changes_Defer = 0;
    lpChanges = 0;
    m_bEnsoniq = false;
    m_lpBufferList = 0;

    m_Listener.vPosition.x = 0.0f;
    m_Listener.vPosition.y = 0.0f;
    m_Listener.vPosition.z = 0.0f;
    m_Listener.vVelocity.x = 0.0f;
    m_Listener.vVelocity.y = 0.0f;
    m_Listener.vVelocity.z = 0.0f;
    m_Listener.vOrientFront.x = 0.0f;
    m_Listener.vOrientFront.y = 0.0f;
    m_Listener.vOrientFront.z = 1.0f;
    m_Listener.vOrientTop.x = 0.0f;
    m_Listener.vOrientTop.y = 1.0f;
    m_Listener.vOrientTop.z = 0.0f;
    m_Listener.flDistanceFactor = 1.0f;
    m_Listener.flRolloffFactor = 1.0f;
    m_Listener.flDopplerFactor = 1.0f;
    m_Listener_Defer = m_Listener;

    m_Source.eax3LP.lRoom = -1000;
    m_Source.eax3LP.lRoomHF = -100;
    m_Source.eax3LP.lRoomLF = 0;
    m_Source.eax3LP.flRoomRolloffFactor = 0.0f;
    m_flEAX3UnsizedDecayTime = 1.49f;
    m_Source.eax3LP.flDecayTime = 1.49f;
    m_Source.eax3LP.flDecayHFRatio = 0.83f;
    m_Source.eax3LP.flDecayLFRatio = 1.0f;
    m_Source.eax3LP.lReflections = -2602;
    m_flEAX3UnsizedReflections = -2602.0f;
    m_flEAX3UnsizedReflectionsDelay = 0.007f;
    m_Source.eax3LP.flReflectionsDelay = 0.007f;
    m_Source.eax3LP.lReverb = 200;
    m_flEAX3UnsizedReverb = 200.0f;
    m_flEAX3UnsizedReverbDelay = 0.011f;
    m_Source.eax3LP.flReverbDelay = 0.011f;
    m_Source.eax3LP.ulEnvironment = 0;
    m_flEAX3UnsizedModulationTimeSize = 7.5f;
    m_flEAX3UnsizedEchoTimeSize = 7.5f;
    m_flEAX3UnsizedReverbDelaySize = 7.5f;
    m_flEAX3UnsizedReverbSize = 7.5f;
    m_flEAX3UnsizedReflectionsDelaySize = 7.5f;
    m_flEAX3UnsizedReflectionsSize = 7.5f;
    m_flEAX3UnsizedDecayTimeSize = 7.5f;
    m_Source.eax3LP.flEnvironmentSize = 7.5f;
    m_Source.eax3LP.flEnvironmentDiffusion = 1.0f;
    m_Source.eax3LP.flAirAbsorptionHF = -5.0f;
    m_Source.eax3LP.flEchoDepth = 0.0f;
    m_flEAX3UnsizedEchoTime = 0.25f;
    m_Source.eax3LP.flEchoTime = 0.25f;
    m_Source.eax3LP.flModulationDepth = 0.0f;
    m_flEAX3UnsizedModulationTime = 0.25f;
    m_Source.eax3LP.flModulationTime = 0.25f;
    m_Source.eax3LP.flHFReference = 5000.0f;
    m_Source.eax3LP.flLFReference = 250.0f;
    m_Source.eax3LP.ulFlags = 63;
    m_Source.eax3LP.vReflectionsPan.x = 0.0f;
    m_Source.eax3LP.vReflectionsPan.y = 0.0f;
    m_Source.eax3LP.vReflectionsPan.z = 0.0f;
    m_Source.eax3LP.vReverbPan.x = 0.0f;
    m_Source.eax3LP.vReverbPan.y = 0.0f;
    m_Source.eax3LP.vReverbPan.z = 0.0f;
    m_Dest.eax3LP = m_Source.eax3LP;

    m_ListenerSlotID = 0;
    m_Source.eax4FXSlot[0].guidLoadEffect = EAX_REVERB_EFFECT;
    m_Source.eax4FXSlot[0].lVolume = 0;
    m_Source.eax4FXSlot[0].lLock = 1;
    m_Source.eax4FXSlot[0].ulFlags = 1;
    m_Source.eax4FXSlot[1].guidLoadEffect = EAX_NULL_GUID;
    m_Source.eax4FXSlot[1].lVolume = 0;
    m_Source.eax4FXSlot[1].lLock = 1;
    m_Source.eax4FXSlot[1].ulFlags = 1;
    m_Source.eax4FXSlot[2] = m_Source.eax4FXSlot[1];
    m_Source.eax4FXSlot[2].lLock = 0;
    m_Source.eax4FXSlot[3] = m_Source.eax4FXSlot[2];
    m_Source.eax4FXSlot[3].lLock = 0;

    m_Source.eax4LPSlot[0].ulEnvironment = 0;
    m_Source.eax4LPSlot[0].flEnvironmentSize = 7.5f;
    m_Source.eax4LPSlot[0].flEnvironmentDiffusion = 1.0f;
    m_Source.eax4LPSlot[0].lRoom = -1000;
    m_Source.eax4LPSlot[0].lRoomHF = -100;
    m_Source.eax4LPSlot[0].lRoomLF = 0;
    m_Source.eax4LPSlot[0].flDecayTime = 1.49f;
    m_Source.eax4LPSlot[0].flDecayHFRatio = 0.83f;
    m_Source.eax4LPSlot[0].flDecayLFRatio = 1.0f;
    m_Source.eax4LPSlot[0].lReflections = -2602;
    m_Source.eax4LPSlot[0].flReflectionsDelay = 0.007f;
    m_Source.eax4LPSlot[0].vReflectionsPan.x = 0.0f;
    m_Source.eax4LPSlot[0].vReflectionsPan.y = 0.0f;
    m_Source.eax4LPSlot[0].vReflectionsPan.z = 0.0f;
    m_Source.eax4LPSlot[0].lReverb = 200;
    m_Source.eax4LPSlot[0].flReverbDelay = 0.011f;
    m_Source.eax4LPSlot[0].vReverbPan.x = 0.0f;
    m_Source.eax4LPSlot[0].vReverbPan.y = 0.0f;
    m_Source.eax4LPSlot[0].vReverbPan.z = 0.0f;
    m_Source.eax4LPSlot[0].flEchoTime = 0.25f;
    m_Source.eax4LPSlot[0].flEchoDepth = 0.0f;
    m_Source.eax4LPSlot[0].flModulationTime = 0.25f;
    m_Source.eax4LPSlot[0].flModulationDepth = 0.0f;
    m_Source.eax4LPSlot[0].flAirAbsorptionHF = -5.0f;
    m_Source.eax4LPSlot[0].flHFReference = 5000.0f;
    m_Source.eax4LPSlot[0].flLFReference = 250.0f;
    m_Source.eax4LPSlot[0].flRoomRolloffFactor = 0.0f;
    m_Source.eax4LPSlot[0].ulFlags = 63;
    m_Source.eax4LPSlot[1] = m_Source.eax4LPSlot[0];
    m_Source.eax4LPSlot[2] = m_Source.eax4LPSlot[0];
    m_Source.eax4LPSlot[3] = m_Source.eax4LPSlot[0];

    for (int i = 0; i < 4; ++i) {
        m_flEAX4UnsizedModulationTimeSize[i] = 7.5f;
        m_flEAX4UnsizedEchoTimeSize[i] = 7.5f;
        m_flEAX4UnsizedReverbDelaySize[i] = 7.5f;
        m_flEAX4UnsizedReverbSize[i] = 7.5f;
        m_flEAX4UnsizedReflectionsDelaySize[i] = 7.5f;
        m_flEAX4UnsizedReflectionsSize[i] = 7.5f;
        m_flEAX4UnsizedDecayTimeSize[i] = 7.5f;
        m_flEAX4UnsizedDecayTime[i] = 1.49f;
        m_flEAX4UnsizedReflections[i] = -2602.0f;
        m_flEAX4UnsizedReflectionsDelay[i] = 0.007f;
        m_flEAX4UnsizedReverb[i] = 200.0f;
        m_flEAX4UnsizedReverbDelay[i] = 0.011f;
        m_flEAX4UnsizedEchoTime[i] = 0.25f;
        m_flEAX4UnsizedModulationTime[i] = 0.25f;
    }

    m_Source.eax4Context.guidPrimaryFXSlotID = EAXPROPERTYID_EAX40_FXSlot0;
    m_Source.eax4Context.flDistanceFactor = 1.0f;
    m_Source.eax4Context.flAirAbsorptionHF = -5.0f;
    m_Source.eax4Context.flHFReference = 5000.0f;
    m_lEAX4ErrorCode = 0;
}

#undef private
extern "C" void __cdecl CodaFree(void* p) { free(p); }
CEAXListener::~CEAXListener() {}
extern "C" const GUID EAX_NULL_GUID            = {1, 2, 3, {4,5,6,7,8,9,10,11}};
extern "C" const GUID EAX_REVERB_EFFECT        = {12,13,14,{15,16,17,18,19,20,21,22}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot0 = {23,24,25,{26,27,28,29,30,31,32,33}};

static bool sameGuid(const GUID& a,const GUID& b) {
    return a.Data1==b.Data1 && a.Data2==b.Data2 && a.Data3==b.Data3 &&
           memcmp(a.Data4,b.Data4,sizeof(a.Data4))==0;
}
static bool listenerDefaults(const LISTENER& x) {
    return x.vPosition.x==0 && x.vPosition.y==0 && x.vPosition.z==0 &&
           x.vVelocity.x==0 && x.vVelocity.y==0 && x.vVelocity.z==0 &&
           x.vOrientFront.x==0 && x.vOrientFront.y==0 && x.vOrientFront.z==1 &&
           x.vOrientTop.x==0 && x.vOrientTop.y==1 && x.vOrientTop.z==0 &&
           x.flDistanceFactor==1 && x.flDopplerFactor==1 && x.flRolloffFactor==1;
}
template<class T> static bool roomDefaults(const T& x) {
    return x.ulEnvironment==0 && x.flEnvironmentSize==7.5f && x.flEnvironmentDiffusion==1 &&
           x.lRoom==-1000 && x.lRoomHF==-100 && x.lRoomLF==0 && x.flDecayTime==1.49f &&
           x.flDecayHFRatio==0.83f && x.flDecayLFRatio==1 && x.lReflections==-2602 &&
           x.flReflectionsDelay==0.007f && x.vReflectionsPan.x==0 && x.vReflectionsPan.y==0 &&
           x.vReflectionsPan.z==0 && x.lReverb==200 && x.flReverbDelay==0.011f &&
           x.vReverbPan.x==0 && x.vReverbPan.y==0 && x.vReverbPan.z==0 &&
           x.flEchoTime==0.25f && x.flEchoDepth==0 && x.flModulationTime==0.25f &&
           x.flModulationDepth==0 && x.flAirAbsorptionHF==-5 && x.flHFReference==5000 &&
           x.flLFReference==250 && x.flRoomRolloffFactor==0 && x.ulFlags==0x3f;
}
static bool check(EAXVERSION version,unsigned char fill) {
    void* memory=malloc(sizeof(CEAXListener));
    if (!memory) return false;
    memset(memory,fill,sizeof(CEAXListener));
    CEAXListener* p=::new(memory) CEAXListener(version);
    bool ok=p->m_EAXVersion==version && p->m_dwFlags==0x2a8 && p->m_dwFlags_Defer==0 &&
            p->m_dwEAX3Changes==0 && p->m_dwEAX3Changes_Defer==0 && p->lpChanges==0 &&
            !p->m_bEnsoniq && p->m_lpBufferList==0 && p->m_ListenerSlotID==0 && p->m_lEAX4ErrorCode==0;
    ok=ok && listenerDefaults(p->m_Listener) && listenerDefaults(p->m_Listener_Defer) &&
       roomDefaults(p->m_Source.eax3LP) && roomDefaults(p->m_Dest.eax3LP);
    const EAXCONTEXTPROPERTIES& context=p->m_Source.eax4Context;
    ok=ok && sameGuid(context.guidPrimaryFXSlotID,EAXPROPERTYID_EAX40_FXSlot0) &&
       context.flDistanceFactor==1 && context.flAirAbsorptionHF==-5 && context.flHFReference==5000;
    for(int i=0;i<4;++i) {
        const EAXFXSLOTPROPERTIES& fx=p->m_Source.eax4FXSlot[i];
        ok=ok && sameGuid(fx.guidLoadEffect,i==0 ? EAX_REVERB_EFFECT : EAX_NULL_GUID) &&
           fx.lVolume==0 && fx.lLock==(i<2 ? 1 : 0) && fx.ulFlags==1 &&
           roomDefaults(p->m_Source.eax4LPSlot[i]);
        ok=ok && p->m_flEAX4UnsizedDecayTime[i]==1.49f && p->m_flEAX4UnsizedDecayTimeSize[i]==7.5f;
        ok=ok && p->m_flEAX4UnsizedReflections[i]==-2602 && p->m_flEAX4UnsizedReflectionsSize[i]==7.5f;
        ok=ok && p->m_flEAX4UnsizedReflectionsDelay[i]==0.007f && p->m_flEAX4UnsizedReflectionsDelaySize[i]==7.5f;
        ok=ok && p->m_flEAX4UnsizedReverb[i]==200 && p->m_flEAX4UnsizedReverbSize[i]==7.5f;
        ok=ok && p->m_flEAX4UnsizedReverbDelay[i]==0.011f && p->m_flEAX4UnsizedReverbDelaySize[i]==7.5f;
        ok=ok && p->m_flEAX4UnsizedEchoTime[i]==0.25f && p->m_flEAX4UnsizedEchoTimeSize[i]==7.5f;
        ok=ok && p->m_flEAX4UnsizedModulationTime[i]==0.25f && p->m_flEAX4UnsizedModulationTimeSize[i]==7.5f;
    }
    ok=ok && p->m_flEAX3UnsizedDecayTime==1.49f && p->m_flEAX3UnsizedDecayTimeSize==7.5f;
    ok=ok && p->m_flEAX3UnsizedReflections==-2602 && p->m_flEAX3UnsizedReflectionsSize==7.5f;
    ok=ok && p->m_flEAX3UnsizedReflectionsDelay==0.007f && p->m_flEAX3UnsizedReflectionsDelaySize==7.5f;
    ok=ok && p->m_flEAX3UnsizedReverb==200 && p->m_flEAX3UnsizedReverbSize==7.5f;
    ok=ok && p->m_flEAX3UnsizedReverbDelay==0.011f && p->m_flEAX3UnsizedReverbDelaySize==7.5f;
    ok=ok && p->m_flEAX3UnsizedEchoTime==0.25f && p->m_flEAX3UnsizedEchoTimeSize==7.5f;
    ok=ok && p->m_flEAX3UnsizedModulationTime==0.25f && p->m_flEAX3UnsizedModulationTimeSize==7.5f;

    unsigned char untouched[sizeof(float)]; memset(untouched,fill,sizeof(untouched));
    ok=ok && memcmp(&p->m_flDecayHFFactor,untouched,sizeof(untouched))==0 &&
             memcmp(&p->m_Dest.flDistanceFactor,untouched,sizeof(untouched))==0;
    p->~CEAXListener(); free(memory); return ok;
}
int main() {
    if (!check(EAX_NONE,0x5a) || !check(EAX4,0xa5)) return 1;
    puts("00c604e0_TEST PASS"); return 0;
}
