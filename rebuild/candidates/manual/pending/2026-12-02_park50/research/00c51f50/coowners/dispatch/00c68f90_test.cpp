#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include "rebuild_abi.h"
#ifndef _MSC_VER
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#include "engine/CEAXListener.h"
extern "C" void FABLE_CDECL CodaFree(void* ptr) { std::free(ptr); }
static long readError(const CEAXListener& context)
{
    long result;
    std::memcpy(&result, reinterpret_cast<const unsigned char*>(&context) + 0x3d4, sizeof(result));
    return result;
}
extern "C" const GUID EAX_REVERB_EFFECT={0x0cf95c8f,0xa3cc,0x4849,{0xb0,0xb6,0x83,0x2e,0xcc,0x18,0x22,0xdf}};
static _CHANGES ClearedEvent,CommittedEvent,InitialEvent;
static int Clears,Commits,SetterCalls,SeenCase,SeenFlags,FixtureCases;
static long SetterResult,CommitResult;
static unsigned long SeenSlot,SeenSize;
static const void* SeenPointer;
static unsigned char SeenValue[32];
CCodaObjectBase::~CCodaObjectBase(){}
CEAXListener::~CEAXListener(){}
void CEAXListener::ClearEvents(){++Clears;lpChanges=&ClearedEvent;}
long CEAXListener::CommitDeferredSettings(){++Commits;lpChanges=&CommittedEvent;return CommitResult;}
static void ResetTest(){Clears=Commits=SetterCalls=0;SeenCase=-1;SeenSlot=SeenSize=0xffffffffUL;SeenPointer=0;SeenFlags=-1;SetterResult=CommitResult=0;memset(SeenValue,0,sizeof(SeenValue));++FixtureCases;}
long CEAXListener::SetReverbAllParameters(unsigned long slot,const EAXREVERBPROPERTIES* value){++SetterCalls;SeenCase=1;SeenSlot=slot;SeenPointer=value;return SetterResult;}
long CEAXListener::SetEnvironment(unsigned long slot,unsigned long value){++SetterCalls;SeenCase=2;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetEnvironmentSize(unsigned long slot,float value){++SetterCalls;SeenCase=3;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetEnvironmentDiffusion(unsigned long slot,float value){++SetterCalls;SeenCase=4;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetRoom(unsigned long slot,long value){++SetterCalls;SeenCase=5;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetRoomHF(unsigned long slot,long value){++SetterCalls;SeenCase=6;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetRoomLF(unsigned long slot,long value){++SetterCalls;SeenCase=7;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetDecayTime(unsigned long slot,float value,bool record,bool clamp){++SetterCalls;SeenCase=8;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));SeenFlags=(record?1:0)|(clamp?2:0);return SetterResult;}
long CEAXListener::SetDecayHFRatio(unsigned long slot,float value){++SetterCalls;SeenCase=9;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetDecayLFRatio(unsigned long slot,float value){++SetterCalls;SeenCase=10;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetReflections(unsigned long slot,long value,bool record,bool clamp){++SetterCalls;SeenCase=11;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));SeenFlags=(record?1:0)|(clamp?2:0);return SetterResult;}
long CEAXListener::SetReflectionsDelay(unsigned long slot,float value,bool record,bool clamp){++SetterCalls;SeenCase=12;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));SeenFlags=(record?1:0)|(clamp?2:0);return SetterResult;}
long CEAXListener::SetReflectionsPan(unsigned long slot,EAXVECTOR value){++SetterCalls;SeenCase=13;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetReverb(unsigned long slot,long value,bool record,bool clamp){++SetterCalls;SeenCase=14;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));SeenFlags=(record?1:0)|(clamp?2:0);return SetterResult;}
long CEAXListener::SetReverbDelay(unsigned long slot,float value,bool record,bool clamp){++SetterCalls;SeenCase=15;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));SeenFlags=(record?1:0)|(clamp?2:0);return SetterResult;}
long CEAXListener::SetReverbPan(unsigned long slot,EAXVECTOR value){++SetterCalls;SeenCase=16;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetEchoTime(unsigned long slot,float value,bool record,bool clamp){++SetterCalls;SeenCase=17;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));SeenFlags=(record?1:0)|(clamp?2:0);return SetterResult;}
long CEAXListener::SetEchoDepth(unsigned long slot,float value){++SetterCalls;SeenCase=18;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetModulationTime(unsigned long slot,float value,bool record,bool clamp){++SetterCalls;SeenCase=19;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));SeenFlags=(record?1:0)|(clamp?2:0);return SetterResult;}
long CEAXListener::SetModulationDepth(unsigned long slot,float value){++SetterCalls;SeenCase=20;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetSlotAirAbsorptionHF(unsigned long slot,float value){++SetterCalls;SeenCase=21;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetSlotHFReference(unsigned long slot,float value){++SetterCalls;SeenCase=22;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetLFReference(unsigned long slot,float value){++SetterCalls;SeenCase=23;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetRoomRolloffFactor(unsigned long slot,float value){++SetterCalls;SeenCase=24;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetReverbFlags(unsigned long slot,unsigned long value){++SetterCalls;SeenCase=25;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetSlotProperty(unsigned long slot,const EAXFXSLOTPROPERTIES& value){++SetterCalls;SeenCase=65537;SeenSlot=slot;SeenPointer=&value;return SetterResult;}
long CEAXListener::SetSlotLoadEffect(unsigned long slot,GUID value){++SetterCalls;SeenCase=65538;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetSlotVolume(unsigned long slot,long value){++SetterCalls;SeenCase=65539;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetSlotLock(unsigned long slot,long value){++SetterCalls;SeenCase=65540;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXListener::SetSlotFlags(unsigned long slot,unsigned long value){++SetterCalls;SeenCase=65541;SeenSlot=slot;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}

struct CaseRecord{unsigned long property,size;int kind;};
static const CaseRecord Cases[]={{0,0,0},{1,sizeof(EAXREVERBPROPERTIES),2},{2,sizeof(unsigned long),1},{3,sizeof(float),1},{4,sizeof(float),1},{5,sizeof(long),1},{6,sizeof(long),1},{7,sizeof(long),1},{8,sizeof(float),4},{9,sizeof(float),1},{10,sizeof(float),1},{11,sizeof(long),4},{12,sizeof(float),4},{13,sizeof(EAXVECTOR),1},{14,sizeof(long),4},{15,sizeof(float),4},{16,sizeof(EAXVECTOR),1},{17,sizeof(float),4},{18,sizeof(float),1},{19,sizeof(float),4},{20,sizeof(float),1},{21,sizeof(float),1},{22,sizeof(float),1},{23,sizeof(float),1},{24,sizeof(float),1},{25,sizeof(unsigned long),1},{65536,0,0},{65537,sizeof(EAXFXSLOTPROPERTIES),2},{65538,sizeof(GUID),1},{65539,sizeof(long),1},{65540,sizeof(long),1},{65541,sizeof(unsigned long),1}};
int main(){CEAXListener context;assert(sizeof(CEAXListener)==0x4f0 && sizeof(_CHANGES)==0x98);for(int i=0;i<4;++i)context.m_Source.eax4FXSlot[i].guidLoadEffect=EAX_REVERB_EFFECT;
 union{float floats[40];unsigned char bytes[160];}payload;for(int i=0;i<40;++i)payload.floats[i]=(float)(i+2);
 void* value=payload.bytes;unsigned long slot=2,size,property;_CHANGES*events;
 for(unsigned int index=0;index<sizeof(Cases)/sizeof(Cases[0]);++index){
 const CaseRecord& c=Cases[index];
 ResetTest();property=c.property;size=c.size;value=payload.bytes;events=&InitialEvent;context.SetEAX4ErrorCode(97);
 assert(context.EAX4FXSlot(slot,property,value,size,&events)==0);assert(Clears==1&&Commits==1&&events==&CommittedEvent);assert(SetterCalls==(c.kind!=0));
 if(c.kind){assert(SeenCase==(int)c.property);if(c.kind==2||c.kind==3)assert(SeenPointer==payload.bytes);else assert(!memcmp(SeenValue,payload.bytes,c.size));if(c.kind==3)assert(SeenSize==size);if(c.kind==4)assert(SeenFlags==1);assert(SeenSlot==slot);}
 ResetTest();property=c.property|0x80000000UL;events=&InitialEvent;
 assert(context.EAX4FXSlot(slot,property,value,size,&events)==(c.property>=0x10000?-3:0));assert(Clears==1&&Commits==0&&events==&InitialEvent);assert(SetterCalls==(c.property<0x10000&&c.kind!=0));
 if(c.kind){
 ResetTest();property=c.property;value=0;size=c.size;events=&InitialEvent;assert(context.EAX4FXSlot(slot,property,value,size,&events)==-3);assert(Clears==1&&!SetterCalls&&!Commits&&events==&InitialEvent);
 ResetTest();value=payload.bytes;size=c.size-1;events=&InitialEvent;assert(context.EAX4FXSlot(slot,property,value,size,&events)==-3);assert(Clears==1&&!SetterCalls&&!Commits&&events==&InitialEvent);
 ResetTest();size=c.size;SetterResult=-12;events=&InitialEvent;assert(context.EAX4FXSlot(slot,property,value,size,&events)==-12);assert(SetterCalls==1&&!Commits&&events==&InitialEvent);
 ResetTest();CommitResult=-13;events=&InitialEvent;assert(context.EAX4FXSlot(slot,property,value,size,&events)==-13);assert(SetterCalls==1&&Commits==1&&events==&InitialEvent);
 ResetTest();property=c.property|0x80000000UL;SetterResult=3;events=&InitialEvent;assert(context.EAX4FXSlot(slot,property,value,size,&events)==(c.property>=0x10000?-3:3));assert(Commits==0&&events==&InitialEvent);
 ResetTest();property=c.property;size=c.size+16;CommitResult=5;events=&InitialEvent;assert(context.EAX4FXSlot(slot,property,value,size,&events)==5);assert(SetterCalls==1&&Commits==1&&events==&CommittedEvent);if(c.kind==3)assert(SeenSize==size);
 }
 }
 ResetTest();property=0x7fffffffUL;size=160;value=payload.bytes;events=&InitialEvent;assert(context.EAX4FXSlot(slot,property,value,size,&events)==-3);assert(Clears==1&&!Commits&&!SetterCalls&&events==&InitialEvent);

 for(slot=0;slot<4;++slot){
 ResetTest();property=2;size=4;events=&InitialEvent;assert(context.EAX4FXSlot(slot,property,value,size,&events)==0);assert(SeenSlot==slot&&Commits==1);
 ResetTest();context.m_Source.eax4FXSlot[slot].guidLoadEffect.Data1^=1;events=&InitialEvent;assert(context.EAX4FXSlot(slot,property,value,size,&events)==-9);assert(Clears==1&&!SetterCalls&&!Commits&&readError(context) == -3&&events==&InitialEvent);context.m_Source.eax4FXSlot[slot].guidLoadEffect=EAX_REVERB_EFFECT;
 }
 ResetTest();slot=4;property=2;size=4;events=&InitialEvent;assert(context.EAX4FXSlot(slot,property,value,size,&events)==-3);assert(Clears==1&&!SetterCalls&&!Commits&&events==&InitialEvent);
 ResetTest();slot=0xffffffffUL;assert(context.EAX4FXSlot(slot,property,value,size,&events)==-3);assert(Clears==1&&!SetterCalls&&!Commits);
puts("00c68f90_TEST PASS");return 0;}
