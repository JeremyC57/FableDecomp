#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#ifndef _MSC_VER
#define __cdecl
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXBuffer.h"

CEAXBuffer::CEAXBuffer(CEAXListener* listener, long, long, EAXVERSION, _CHANGES**)
    : m_lpEAXListener(listener) {}
extern "C" void __cdecl CodaFree(void* p) { free(p); }
static _CHANGES ClearedEvent,CommittedEvent,InitialEvent;
static int Clears,Commits,SetterCalls,SeenCase,SeenFlags,FixtureCases;
static long SetterResult,CommitResult;
static unsigned long SeenSlot,SeenSize;
static const void* SeenPointer;
static unsigned char SeenValue[32];
CCodaObjectBase::~CCodaObjectBase(){}
CEAXListener::~CEAXListener(){}
CEAXBuffer::~CEAXBuffer(){}
void CEAXListener::ClearEvents(){++Clears;lpChanges=&ClearedEvent;}
long CEAXListener::CommitDeferredSettings(){++Commits;lpChanges=&CommittedEvent;return CommitResult;}
int CEAXBuffer::CommitEAX3(){return m_lpEAXListener->CommitDeferredSettings();}
static void ResetTest(){Clears=Commits=SetterCalls=0;SeenCase=-1;SeenSlot=SeenSize=0xffffffffUL;SeenPointer=0;SeenFlags=-1;SetterResult=CommitResult=0;memset(SeenValue,0,sizeof(SeenValue));++FixtureCases;}
long CEAXBuffer::SetAllParameters(const EAXSOURCEPROPERTIES* value){++SetterCalls;SeenCase=1;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetObstructionParameters(const EAXOBSTRUCTIONPROPERTIES* value){++SetterCalls;SeenCase=2;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetOcclusionParameters(const EAXOCCLUSIONPROPERTIES* value){++SetterCalls;SeenCase=3;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetExclusionParameters(const EAXEXCLUSIONPROPERTIES* value){++SetterCalls;SeenCase=4;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetDirect(long value){++SetterCalls;SeenCase=5;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetDirectHF(long value){++SetterCalls;SeenCase=6;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetRoom(long value){++SetterCalls;SeenCase=7;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetRoomHF(long value){++SetterCalls;SeenCase=8;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetObstruction(long value){++SetterCalls;SeenCase=9;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetObstructionLFRatio(float value){++SetterCalls;SeenCase=10;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetOcclusion(long value){++SetterCalls;SeenCase=11;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetOcclusionLFRatio(float value){++SetterCalls;SeenCase=12;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetOcclusionRoomRatio(float value){++SetterCalls;SeenCase=13;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetOcclusionDirectRatio(float value){++SetterCalls;SeenCase=14;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetExclusion(long value){++SetterCalls;SeenCase=15;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetExclusionLFRatio(float value){++SetterCalls;SeenCase=16;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetOutsideVolumeHF(long value){++SetterCalls;SeenCase=17;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetDopplerFactor(float value){++SetterCalls;SeenCase=18;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetRolloffFactor(float value){++SetterCalls;SeenCase=19;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetRoomRolloffFactor(float value){++SetterCalls;SeenCase=20;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetAirAbsorptionFactor(float value){++SetterCalls;SeenCase=21;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetFlags(unsigned long value){++SetterCalls;SeenCase=22;memcpy(SeenValue,&value,sizeof(value));return SetterResult;}
long CEAXBuffer::SetSendParameters(const EAXSOURCESENDPROPERTIES* value,unsigned long size){++SetterCalls;SeenCase=23;SeenSize=size;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetAllSendParameters(const EAXSOURCEALLSENDPROPERTIES* value,unsigned long size){++SetterCalls;SeenCase=24;SeenSize=size;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetOcclusionSendParameters(const EAXSOURCEOCCLUSIONSENDPROPERTIES* value,unsigned long size){++SetterCalls;SeenCase=25;SeenSize=size;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetExclusionSendParameters(const EAXSOURCEEXCLUSIONSENDPROPERTIES* value,unsigned long size){++SetterCalls;SeenCase=26;SeenSize=size;SeenPointer=value;return SetterResult;}
long CEAXBuffer::SetActiveFXSlotID(const GUID* value,unsigned long size){++SetterCalls;SeenCase=27;SeenSize=size;SeenPointer=value;return SetterResult;}
struct CaseRecord{unsigned long property,size;int kind;};
static const CaseRecord Cases[]={{0,0,0},{1,sizeof(EAXSOURCEPROPERTIES),2},{2,sizeof(EAXOBSTRUCTIONPROPERTIES),2},{3,sizeof(EAXOCCLUSIONPROPERTIES),2},{4,sizeof(EAXEXCLUSIONPROPERTIES),2},{5,sizeof(long),1},{6,sizeof(long),1},{7,sizeof(long),1},{8,sizeof(long),1},{9,sizeof(long),1},{10,sizeof(float),1},{11,sizeof(long),1},{12,sizeof(float),1},{13,sizeof(float),1},{14,sizeof(float),1},{15,sizeof(long),1},{16,sizeof(float),1},{17,sizeof(long),1},{18,sizeof(float),1},{19,sizeof(float),1},{20,sizeof(float),1},{21,sizeof(float),1},{22,sizeof(unsigned long),1},{23,sizeof(EAXSOURCESENDPROPERTIES),3},{24,sizeof(EAXSOURCEALLSENDPROPERTIES),3},{25,sizeof(EAXSOURCEOCCLUSIONSENDPROPERTIES),3},{26,sizeof(EAXSOURCEEXCLUSIONSENDPROPERTIES),3},{27,sizeof(GUID),3}};
int main()
{
 CEAXListener context;
 CEAXBuffer source(&context, 0, 0, static_cast<EAXVERSION>(0), 0);
 assert(sizeof(CEAXListener) == 0x4f0 && sizeof(CEAXBuffer) == 0x3c0 && sizeof(_CHANGES) == 0x98);
 union{float floats[40];unsigned char bytes[160];}payload;for(int i=0;i<40;++i)payload.floats[i]=(float)(i+2);
 void* value=payload.bytes;unsigned long slot=2,size,property;_CHANGES*events;
 for(unsigned int index=0;index<sizeof(Cases)/sizeof(Cases[0]);++index){
 const CaseRecord& c=Cases[index];
 ResetTest();property=c.property;size=c.size;value=payload.bytes;events=&InitialEvent;
 assert(source.EAX4Source(property,value,size,&events)==0);assert(Clears==1&&Commits==1&&events==&CommittedEvent);assert(SetterCalls==(c.kind!=0));
 if(c.kind){assert(SeenCase==(int)c.property);if(c.kind==2||c.kind==3)assert(SeenPointer==payload.bytes);else assert(!memcmp(SeenValue,payload.bytes,c.size));if(c.kind==3)assert(SeenSize==size);if(c.kind==4)assert(SeenFlags==1);}
 ResetTest();property=c.property|0x80000000UL;events=&InitialEvent;
 assert(source.EAX4Source(property,value,size,&events)==0);assert(Clears==1&&Commits==0&&events==&InitialEvent);assert(SetterCalls==(c.kind!=0));
 if(c.kind){
 ResetTest();property=c.property;value=0;size=c.size;events=&InitialEvent;assert(source.EAX4Source(property,value,size,&events)==-3);assert(Clears==1&&!SetterCalls&&!Commits&&events==&InitialEvent);
 ResetTest();value=payload.bytes;size=c.size-1;events=&InitialEvent;assert(source.EAX4Source(property,value,size,&events)==-3);assert(Clears==1&&!SetterCalls&&!Commits&&events==&InitialEvent);
 ResetTest();size=c.size;SetterResult=-12;events=&InitialEvent;assert(source.EAX4Source(property,value,size,&events)==-12);assert(SetterCalls==1&&!Commits&&events==&InitialEvent);
 ResetTest();CommitResult=-13;events=&InitialEvent;assert(source.EAX4Source(property,value,size,&events)==-13);assert(SetterCalls==1&&Commits==1&&events==&InitialEvent);
 ResetTest();property=c.property|0x80000000UL;SetterResult=3;events=&InitialEvent;assert(source.EAX4Source(property,value,size,&events)==3);assert(Commits==0&&events==&InitialEvent);
 ResetTest();property=c.property;size=c.size+16;CommitResult=5;events=&InitialEvent;assert(source.EAX4Source(property,value,size,&events)==5);assert(SetterCalls==1&&Commits==1&&events==&CommittedEvent);if(c.kind==3)assert(SeenSize==size);
 }
 }
 ResetTest();property=0x7fffffffUL;size=160;value=payload.bytes;events=&InitialEvent;assert(source.EAX4Source(property,value,size,&events)==-3);assert(Clears==1&&!Commits&&!SetterCalls&&events==&InitialEvent);
puts("00c68510_TEST PASS");return 0;}