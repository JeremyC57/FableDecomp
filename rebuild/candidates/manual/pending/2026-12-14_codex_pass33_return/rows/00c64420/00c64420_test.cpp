#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#ifndef FABLE_TEST_EAX_FAMILY
// Test-only friend for the direct private call. Keep private access and
// the production mangled name. No listener bridge or replacement service.
struct ListenerFixture;
#define private private: friend struct ::ListenerFixture; private
#endif
#include "engine/CEAXListener.h"
#ifndef FABLE_TEST_EAX_FAMILY
#undef private
#endif
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot0 = {0xc4d79f1e, 0xf1ac, 0x436b, {0xa8, 0x1d, 0xa7, 0x38, 0xe7, 0x4, 0x54, 0x69}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot1 = {0x8c00e96, 0x74be, 0x4491, {0x93, 0xaa, 0xe8, 0xad, 0x35, 0xa4, 0x91, 0x17}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot2 = {0x1d433b88, 0xf0f6, 0x4637, {0x91, 0x9f, 0x60, 0xe7, 0xe0, 0x6b, 0x5e, 0xdd}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot3 = {0xefff08ea, 0xc7d8, 0x44ab, {0x93, 0xad, 0x6d, 0xbd, 0x5f, 0x91, 0x0, 0x64}};
extern "C" const GUID EAX_NULL_GUID = {0x0, 0x0, 0x0, {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}};
extern "C" const GUID EAX_REVERB_EFFECT = {0xcf95c8f, 0xa3cc, 0x4849, {0xb0, 0xb6, 0x83, 0x2e, 0xcc, 0x18, 0x22, 0xdf}};

#ifdef FABLE_TEST_EAX_FAMILY
union ListenerImage { double alignment; unsigned char bytes[sizeof(CEAXListener)]; };
static unsigned int allocations, frees;
extern "C" inline void __cdecl CodaFree(void* p) { ++frees; free(p); }
#include "engine/CEAXBuffer.h"
inline int CEAXBuffer::CommitEAX3() { abort(); return -1; }
inline void CEAXListener::AddToChangesList(IDENTIFIER id,unsigned long property,void*,long) {
    _CHANGES* record=static_cast<_CHANGES*>(calloc(1,sizeof(_CHANGES)));
    assert(record);
    record->id=id;
    record->property=property;
    record->next=lpChanges;
    lpChanges=record;
    ++allocations;
}

static int applyContext(CEAXListener& listener,unsigned long mode,void* input) {
    EAXCONTEXTPROPERTIES* ctx=static_cast<EAXCONTEXTPROPERTIES*>(input);
    _CHANGES* events=reinterpret_cast<_CHANGES*>(1);
    int result=listener.EAX4Context(0x80000000u|(mode?1:2),mode ? input : &ctx->guidPrimaryFXSlotID,
                           mode ? sizeof(*ctx) : sizeof(GUID),&events);
    assert(events==reinterpret_cast<_CHANGES*>(1));
    return result;
}
static void setError(CEAXListener& instance,long error) {
    memcpy(reinterpret_cast<unsigned char*>(&instance)+0x3d4,&error,sizeof(error));
}
static bool sameGUID(const GUID& left,const GUID& right) {
    return memcmp(&left,&right,sizeof(GUID))==0;
}
static int oracle(CEAXListener& e,const EAXCONTEXTPROPERTIES& p,int slot,bool caller) {
    if ((caller && (p.flAirAbsorptionHF < -100 || p.flAirAbsorptionHF > 0 ||
                    p.flHFReference < 1000 || p.flHFReference > 20000)) || slot==5) {
        setError(e,-2);return -3;
    }
    if (!sameGUID(e.m_Source.eax4Context.guidPrimaryFXSlotID,p.guidPrimaryFXSlotID)) {
        e.m_Source.eax4Context.guidPrimaryFXSlotID=p.guidPrimaryFXSlotID;
        e.m_ListenerSlotID=slot==4 ? ~0ul : slot;
        e.m_dwEAX3Changes|=0x4000000;
        bool enabled=slot<4 && sameGUID(e.m_Source.eax4FXSlot[slot].guidLoadEffect,EAX_REVERB_EFFECT) &&
                     (e.m_Source.eax4FXSlot[slot].ulFlags&1);
        if (enabled) {
            memcpy(&e.m_Dest.eax3LP,&e.m_Source.eax4LPSlot[slot],sizeof(e.m_Dest.eax3LP));
            long volume=e.m_Dest.eax3LP.lRoom+e.m_Source.eax4FXSlot[slot].lVolume;
            e.m_Dest.eax3LP.lRoom=volume < -10000 ? -10000 : volume;
            e.m_dwEAX3Changes|=0x1000000;
        } else {
            e.m_Dest.eax3LP.lRoom=-10000;
            e.m_Dest.eax3LP.flAirAbsorptionHF=e.m_Source.eax4Context.flAirAbsorptionHF;
            e.m_Dest.eax3LP.flHFReference=e.m_Source.eax4Context.flHFReference;
            e.m_dwEAX3Changes|=0x180008;
        }
    }
    if (!caller) return 0;
    if (p.flDistanceFactor<=0) { setError(e,-2);return -3; }
    if (p.flDistanceFactor!=e.m_Source.eax4Context.flDistanceFactor) {
        e.m_Source.eax4Context.flDistanceFactor=p.flDistanceFactor;
        e.m_dwEAX3Changes|=0x2000000;
    }
    bool global=e.m_ListenerSlotID==~0ul ||
                !sameGUID(e.m_Source.eax4FXSlot[e.m_ListenerSlotID].guidLoadEffect,EAX_REVERB_EFFECT) ||
                !(e.m_Source.eax4FXSlot[e.m_ListenerSlotID].ulFlags&1);
    if (p.flAirAbsorptionHF!=e.m_Source.eax4Context.flAirAbsorptionHF) {
        e.m_Source.eax4Context.flAirAbsorptionHF=p.flAirAbsorptionHF;
        if (global) {e.m_Dest.eax3LP.flAirAbsorptionHF=p.flAirAbsorptionHF;e.m_dwEAX3Changes|=0x80000;}
    }
    if (p.flHFReference!=e.m_Source.eax4Context.flHFReference) {
        e.m_Source.eax4Context.flHFReference=p.flHFReference;
        if (global) {e.m_Dest.eax3LP.flHFReference=p.flHFReference;e.m_dwEAX3Changes|=0x100000;}
    }
    return 0;
}
int main() {
    CodaFree(0);
    assert(frees==1);
    frees=0;
    const GUID* ids[]={&EAXPROPERTYID_EAX40_FXSlot0,&EAXPROPERTYID_EAX40_FXSlot1,
                       &EAXPROPERTYID_EAX40_FXSlot2,&EAXPROPERTYID_EAX40_FXSlot3,&EAX_NULL_GUID,&EAX_REVERB_EFFECT};
    assert(sizeof(CEAXListener)==0x4f0);
    unsigned count=0;
    assert(&CEAXBuffer::CommitEAX3 && &CEAXListener::AddToChangesList);
    for (int mode=0;mode<2;++mode) for(int old=0;old<5;++old) for(int next=0;next<6;++next)
        for(int flags=0;flags<8;++flags) for(int input=0;input<6;++input) {
            ListenerImage image, reference;
            memset(&image,0,sizeof image);
            memset(&reference,0,sizeof reference);
            CEAXListener& live=*reinterpret_cast<CEAXListener*>(image.bytes);
            CEAXListener& expected=*reinterpret_cast<CEAXListener*>(reference.bytes);
            memset(reinterpret_cast<unsigned char*>(&live)+4,0x35,sizeof(live)-4);
            live.m_Source.eax4Context.guidPrimaryFXSlotID=*ids[old];
            live.m_ListenerSlotID=old<4 ? old : ~0ul;
            live.lpChanges=0;live.m_lpBufferList=0;
            live.m_dwEAX3Changes=0x81;
            live.m_Source.eax4Context.flAirAbsorptionHF=-15.0f;
            live.m_Source.eax4Context.flHFReference=12000.0f;
            live.m_Source.eax4Context.flDistanceFactor=2.0f;
            for(int k=0;k<4;++k) {
                live.m_Source.eax4FXSlot[k].guidLoadEffect=(flags&1) ? EAX_REVERB_EFFECT : EAX_NULL_GUID;
                live.m_Source.eax4FXSlot[k].ulFlags=(flags&2) ? 3u : 2u;
                live.m_Source.eax4FXSlot[k].lVolume=-1000;
                memset(&live.m_Source.eax4LPSlot[k],0x10+k,sizeof(live.m_Source.eax4LPSlot[k]));
                live.m_Source.eax4LPSlot[k].lRoom=(flags&4) ? -9200 : -8000;
            }
            memcpy(reinterpret_cast<unsigned char*>(&expected)+4,reinterpret_cast<unsigned char*>(&live)+4,sizeof(live)-4);
            EAXCONTEXTPROPERTIES p=live.m_Source.eax4Context;
            p.guidPrimaryFXSlotID=*ids[next];
            if(input==1) p.flDistanceFactor=0;
            if(input==2) p.flAirAbsorptionHF=1;
            if(input==3) p.flHFReference=25000;
            if(input==4) { p.flDistanceFactor=10;p.flAirAbsorptionHF=-100;p.flHFReference=1000; }
            if(input==5) { p.flAirAbsorptionHF=0;p.flHFReference=20000; }
            int result=oracle(expected,p,next,mode!=0);
            assert(applyContext(live,mode,&p)==result);
            assert(memcmp(&live,&expected,sizeof(live))==0);
            ++count;
        }
    ListenerImage activeImage;
    memset(&activeImage,0,sizeof activeImage);
    CEAXListener& commits=*reinterpret_cast<CEAXListener*>(activeImage.bytes);
    memset(reinterpret_cast<unsigned char*>(&commits)+4,0,sizeof(commits)-4);
    EAXCONTEXTPROPERTIES active={EAXPROPERTYID_EAX40_FXSlot1,1.0f,-5.0f,7000.0f};
    _CHANGES* events=0;
    assert(commits.EAX4Context(1,&active,sizeof(active),&events)==0);
    assert(events && commits.lpChanges==events && commits.m_dwEAX3Changes==0 && allocations>0);
    unsigned int existing=allocations;
    assert(commits.EAX4Context(2,&active.guidPrimaryFXSlotID,sizeof(GUID)-1,&events)==-3);
    assert(frees==existing && commits.lpChanges==0);
    assert(commits.EAX4Context(2,0,sizeof(GUID),&events)==-3);
    assert(commits.EAX4Context(0,0,0,&events)==0 && events==0);
    assert(commits.EAX4Context(7,0,0,&events)==-3);
    long readOnly=0;
    assert(commits.EAX4Context(6,&readOnly,sizeof(readOnly),&events)==-3);
    assert(commits.EAX4Context(3,&active.flDistanceFactor,sizeof(float),&events)==0);
    assert(commits.EAX4Context(4,&active.flAirAbsorptionHF,sizeof(float),&events)==0);
    assert(commits.EAX4Context(5,&active.flHFReference,sizeof(float),&events)==0);
    count+=9;
    printf("%u cases\n",count);puts("00c64420_TEST PASS");return 0;
}

#else

struct ListenerFixture {
    static int apply(CEAXListener& listener,GUID id) {
        return listener.SetEAX4ContextPrimaryFXSlotID(id);
    }
};
union ListenerImage { double alignment; unsigned char bytes[sizeof(CEAXListener)]; };
static void setError(CEAXListener& instance,long error) {
    memcpy(reinterpret_cast<unsigned char*>(&instance)+0x3d4,&error,sizeof(error));
}
static bool sameGUID(const GUID& left,const GUID& right) {
    return memcmp(&left,&right,sizeof(GUID))==0;
}
static int oracle(CEAXListener& e,const EAXCONTEXTPROPERTIES& p,int slot) {
    if (slot == 5) {
        setError(e,-2);return -3;
    }
    if (!sameGUID(e.m_Source.eax4Context.guidPrimaryFXSlotID,p.guidPrimaryFXSlotID)) {
        e.m_Source.eax4Context.guidPrimaryFXSlotID=p.guidPrimaryFXSlotID;
        e.m_ListenerSlotID=slot==4 ? ~0ul : slot;
        e.m_dwEAX3Changes|=0x4000000;
        bool enabled=slot<4 && sameGUID(e.m_Source.eax4FXSlot[slot].guidLoadEffect,EAX_REVERB_EFFECT) &&
                     (e.m_Source.eax4FXSlot[slot].ulFlags&1);
        if (enabled) {
            memcpy(&e.m_Dest.eax3LP,&e.m_Source.eax4LPSlot[slot],sizeof(e.m_Dest.eax3LP));
            long volume=e.m_Dest.eax3LP.lRoom+e.m_Source.eax4FXSlot[slot].lVolume;
            e.m_Dest.eax3LP.lRoom=volume < -10000 ? -10000 : volume;
            e.m_dwEAX3Changes|=0x1000000;
        } else {
            e.m_Dest.eax3LP.lRoom=-10000;
            e.m_Dest.eax3LP.flAirAbsorptionHF=e.m_Source.eax4Context.flAirAbsorptionHF;
            e.m_Dest.eax3LP.flHFReference=e.m_Source.eax4Context.flHFReference;
            e.m_dwEAX3Changes|=0x180008;
        }
    }
    return 0;
}
int main() {
    const GUID* ids[]={&EAXPROPERTYID_EAX40_FXSlot0,&EAXPROPERTYID_EAX40_FXSlot1,
                       &EAXPROPERTYID_EAX40_FXSlot2,&EAXPROPERTYID_EAX40_FXSlot3,&EAX_NULL_GUID,&EAX_REVERB_EFFECT};
    assert(sizeof(CEAXListener)==0x4f0);
    unsigned count=0;
    for(int old=0;old<5;++old) for(int next=0;next<6;++next)
        for(int flags=0;flags<8;++flags) for(int input=0;input<6;++input) {
            ListenerImage source, reference;
            memset(&source, 0, sizeof source);
            memset(&reference, 0, sizeof reference);
            CEAXListener& live = *reinterpret_cast<CEAXListener*>(source.bytes);
            CEAXListener& expected = *reinterpret_cast<CEAXListener*>(reference.bytes);
            memset(reinterpret_cast<unsigned char*>(&live)+4,0x35,sizeof(live)-4);
            live.m_Source.eax4Context.guidPrimaryFXSlotID=*ids[old];
            live.m_ListenerSlotID=old<4 ? old : ~0ul;
            live.lpChanges=0;live.m_lpBufferList=0;
            live.m_dwEAX3Changes=0x81;
            live.m_Source.eax4Context.flAirAbsorptionHF=-15.0f;
            live.m_Source.eax4Context.flHFReference=12000.0f;
            live.m_Source.eax4Context.flDistanceFactor=2.0f;
            for(int k=0;k<4;++k) {
                live.m_Source.eax4FXSlot[k].guidLoadEffect=(flags&1) ? EAX_REVERB_EFFECT : EAX_NULL_GUID;
                live.m_Source.eax4FXSlot[k].ulFlags=(flags&2) ? 3u : 2u;
                live.m_Source.eax4FXSlot[k].lVolume=-500*input;
                memset(&live.m_Source.eax4LPSlot[k],0x10+k,sizeof(live.m_Source.eax4LPSlot[k]));
                live.m_Source.eax4LPSlot[k].lRoom=(flags&4) ? -9200 : -8000;
            }
            memcpy(reinterpret_cast<unsigned char*>(&expected)+4,reinterpret_cast<unsigned char*>(&live)+4,sizeof(live)-4);
            EAXCONTEXTPROPERTIES p=live.m_Source.eax4Context;
            p.guidPrimaryFXSlotID=*ids[next];
            int result=oracle(expected,p,next);
            assert(ListenerFixture::apply(live,p.guidPrimaryFXSlotID)==result);
            assert(memcmp(&live,&expected,sizeof(live))==0);
            ++count;
        }
    printf("%u cases\n",count);puts("00c64420_TEST PASS");return 0;
}

#endif
