#define FABLE_RETAIL_CPKVOICEPARAMS_STREAM_REQUEST
#include "engine/LHA_CEventPlayOptions.h"
#define FABLE_RETAIL_CSCRIPTHOST_STREAMED_BANK
#define FABLE_RETAIL_CPOOLEDRESOURCE_DEACTIVATE
// 012117a5 CSoundEventManager::PlayStreamed parent00c12e50 real-object behavior test
// Flags: none
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <new>
#ifndef _MSC_VER
#define __fastcall
#define __cdecl
#define __stdcall
#define __declspec(x)
#define __int64 long long
#define FABLE_PORTABLE
#endif
#define FABLE_RETAIL_PASS23_HOST_TEST_ABI
// 012117a5 CSoundEventManager::PlayStreamed parent00c12e50 and generated cleanup
// Leaf: ?PlayStreamed@CSoundEventManager@@UAEJPAVCScriptHost@@JKPBUInput@@@Z
// Flags: /EHsc
#define FABLE_RETAIL_CPKVOICEPARAMS_STREAM_REQUEST
#define FABLE_RETAIL_STREAMED_TYPED_MANAGER_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_PASS22
#include "libpk/CSoundEventManager.h"
#include "libpk/CPooledResource.h"
#include "libpk/CDriver.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_settingsLock;

// Use PlayStreamed from the separate graded production object.

void CSoundEventManager::AddToWorld(void*) { abort(); }
void CSoundEventManager::SetMember888(long) { abort(); }
void CSoundEventManager::SetWorldMode(bool) { abort(); }
void CSoundEventManager::SetMember7cc(long) { abort(); }
void* CSoundEventManager::GetWorldSelection() { abort(); }
void* CSoundEventManager::FindInWorld(void*) { abort(); }
void CSoundEventManager::SetMember884(unsigned char) { abort(); }
void CSoundEventManager::SetWorldGain(float) { abort(); }
float CSoundEventManager::GetWorldGain() { abort(); }
long CSoundEventManager::SetWorldEnabled(void*) { abort(); }
int CSoundEventManager::IsWorldRunning() { abort(); }
long CSoundEventManager::SetWorldState(void*) { abort(); }
void CSoundEventManager::SetListenerFrame(const CSoundPosition*,const CSoundPosition*,const CSoundPosition*) { abort(); }
void CSoundEventManager::SetListenerPosition(const CSoundPosition*) { abort(); }
int CStreamBankLookup::IsEqual(const void*,const void*)const { abort(); }
int CStreamBankLookup::IsLess(const void*,const void*)const { abort(); }
int CStreamBankLookup::IsKeyEqual(const void*,const void*)const { abort(); }
int CStreamBankLookup::IsKeyLess(const void*,const void*)const { abort(); }
void CStreamBankLookup::TransferAllFrom(CStreamBankLookup*) { abort(); }
int CSoundEventList::IsEqual(const void*,const void*)const { abort(); }
int CSoundEventList::IsLess(const void*,const void*)const { abort(); }
int CSoundEventList::IsKeyEqual(const void*,const void*)const { abort(); }
int CSoundEventList::IsKeyLess(const void*,const void*)const { abort(); }
void CSoundEventList::TransferAllFrom(CSoundEventList*) { abort(); }
CSoundEvent* CSoundEventList::FindByKey(const CSampleRef*) { abort(); }
int CSoundEventSet::IsEqual(const void*,const void*)const { abort(); }
int CSoundEventSet::IsLess(const void*,const void*)const { abort(); }
int CSoundEventSet::IsKeyEqual(const void*,const void*)const { abort(); }
int CSoundEventSet::IsKeyLess(const void*,const void*)const { abort(); }
void CHandleBasedMemoryPool_012b4098::MoveResource(void* resource, long handle, void* from, void* to, unsigned long size) { abort(); }
int CHandleBasedMemoryPool_012b4098::CanMoveResource(void* resource, long handle) { abort(); }
void CHandleBasedMemoryPool_012b4098::ValidateResource(void* resource) { abort(); }
void CPooledResource::ResetLevel(CSoundEventManager*) { abort(); }
void CPooledResource::SetUserGain(CSoundEventManager*,float) { abort(); }
void CPooledResource::SetPlaybackParameter(CSoundEventManager*,float) { abort(); }
void CPooledResource::ResetPlaybackState(CSoundEventManager*) { abort(); }
void CPooledResource::Set3DPosition(CSoundEventManager*,const CSoundPosition&) { abort(); }
void CPooledResource::SetPositionParameters(CSoundEventManager*,float,float) { abort(); }
void CPooledResource::ApplyPan(CSoundEventManager*,float) { abort(); }
bool CPooledResource::GetPositionFlag(CSoundEventManager*) { abort(); }
long* CSoundEvent::GetIndexSlot() { abort(); }
void CSoundEvent::ResetLevel(CSoundEventManager* manager) { abort(); }
void CSoundEvent::SetUserGain(CSoundEventManager* manager,float gain) { abort(); }
void CSoundEvent::SetPlaybackParameter(CSoundEventManager* manager,float value) { abort(); }
void CSoundEvent::ResetPlaybackState(CSoundEventManager* manager) { abort(); }
void CSoundEvent::Set3DPosition(CSoundEventManager* manager,const CSoundPosition& position) { abort(); }
void CSoundEvent::SetPositionParameters(CSoundEventManager* manager,float first,float second) { abort(); }
void CSoundEvent::ApplyPan(CSoundEventManager* manager,float pan) { abort(); }
bool CSoundEvent::GetPositionFlag(CSoundEventManager* manager) { abort(); }
void CStreamBlockReader::Close() { abort(); }

static LHA::CEventPlayOptions Options;
static unsigned short ObservedMask;
static unsigned int Sequence;
static unsigned char SampleByte;
static CSoundEventManager* Manager;
static CScriptHost* Bank;
static CSoundEvent* Resident;
static CStreamBlockReader* Stream;
static CPooledResource* LiveRequest;
static CPKVoiceParams* ExpectedParams;
static int LockDepth,Enters,Leaves,ParamCtor,Loads,Allocations,Created,Destroyed,Activated,Released,ReadCalls,BlockCalls,SampleQueries,DriverQueries,DriverCalls;
static int Mode,AllocFail,ReadResult,ThrowAt;
static long Position,Padding,FirstID,Owner;
static unsigned long Size,BlockSize;
static void* SampleToken=&SampleByte;
static CDriver ResidentDriver;
static CDriver* DriverToken=&ResidentDriver;
static bool Cleaning;
static unsigned char ExpectedRequestVtable[sizeof(void*)];
struct PoolArea { CHeader Header; unsigned char Data[512]; };
static PoolArea Area;
static CHeader* Handles[2];
static unsigned long Offset(){return (unsigned long)Position%BlockSize;}
static unsigned long Tail(){unsigned long used=Offset()+Size;return (BlockSize-used%BlockSize)%BlockSize;}
static void Locked(){assert(LockDepth==1&&!Cleaning);}
static void VerifyFields(const CPKVoiceParams* voice)
{
    assert(voice == ExpectedParams);
    assert(voice->m_emitterId == Options.EmitterId && voice->m_userData == Options.UserData);
    assert(voice->m_volume == Options.Gain && voice->m_pitch == Options.Pitch);
    assert(voice->m_is3D == Options.Is3D && voice->Position.Relative == Options.HeadRelative);
    assert(voice->Position.Position.X == Options.Pos.X && voice->Position.Position.Y == Options.Pos.Y);
    assert(voice->Position.Position.Z == Options.Pos.Z && voice->m_pan == Options.Pan);
    assert(voice->m_callbacks == Options.WhichCallbacks);
}
static void CheckLoaded(const CPKVoiceParams* voice)
{
    VerifyFields(voice);
    assert(ObservedMask == (Options.WhichParams & 0x3ff) && Sequence == 12 && Loads == 1);
}
static void MaybeThrow(int n){
#if !defined(_MSC_VER) || defined(_CPPUNWIND)
 if(ThrowAt==n)throw n;
#else
 assert(!ThrowAt);(void)n;
#endif
}
void* operator new(size_t bytes)
{
    void* memory = malloc(bytes);
    if (!memory) throw std::bad_alloc();
    if (bytes == sizeof(CPooledResource) && LockDepth == 1) {
        assert(!LiveRequest);
        LiveRequest = static_cast<CPooledResource*>(memory);
        ++Created;
    }
    return memory;
}
void operator delete(void* memory)
{
    if (memory && memory == LiveRequest) {
        assert(Cleaning || LockDepth == 1);
        if (Activated) assert(!memcmp(memory, ExpectedRequestVtable, sizeof ExpectedRequestVtable));
        LiveRequest = 0;
        ++Destroyed;
    }
    free(memory);
}
PKCCriticalSection::PKCCriticalSection(){}PKCCriticalSection::~PKCCriticalSection(){}
void PKCCriticalSection::Enter(){assert(LockDepth==0 || ((Mode==1 || Mode==2) && LockDepth==1));++LockDepth;++Enters;}
void PKCCriticalSection::Leave(){assert(LockDepth==1 || LockDepth==2);--LockDepth;++Leaves;}
PKCCriticalSection g_settingsLock;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection*p):m_pSection(p),m_tick(0){assert(p==&g_settingsLock);p->Enter();}
PKCProtectionInstance::~PKCProtectionInstance(){assert(m_pSection==&g_settingsLock);m_pSection->Leave();}

// Real shared list types are constructed normally. Their external container work is controlled here.
template<class T>void PKCTRList<T>::MorphToArray(){abort();}
template<class T>void PKCTRList<T>::MorphToTree(){abort();}
template<class T>T*PKCTRList<T>::Find(const T*){abort();return 0;}
template<class T>void PKCTRList<T>::Remove(T* item)
{
    assert(Cleaning || LockDepth == 1);
    assert((void*)this == (void*)&Manager->m_events && (void*)item == (void*)LiveRequest);
    assert(LiveRequest->m_state == 2);
    ++Released;
}
template<class T>void PKCTRList<T>::Add(T*p){Locked();assert((void*)this==(void*)&Manager->m_events);assert((void*)p==(void*)LiveRequest);assert(LiveRequest->m_state==1);
    assert(LiveRequest->m_handle==1 && LiveRequest->m_id==FirstID && LiveRequest->m_padding==Padding);
    assert(LiveRequest->m_size==Size && LiveRequest->m_offset==Offset() && LiveRequest->m_tail==Tail());
    assert(LiveRequest->m_key==(unsigned long)Position && LiveRequest->m_pBank==Bank && !LiveRequest->m_flag);
    CheckLoaded(&LiveRequest->m_params);
    memcpy(ExpectedRequestVtable, LiveRequest, sizeof ExpectedRequestVtable);
    ++Activated;}
template<class T>void PKCTRList<T>::ForEach(void*){abort();}
template<class T>T*PKCTRList<T>::GetFirst(){abort();return 0;}
template<class T>T*PKCTRList<T>::GetLast(){abort();return 0;}
template<class T>T*PKCTRList<T>::GetItemByIndex(long){abort();return 0;}
template<class T>void PKCTRList<T>::Reserve(long){abort();}
template<class T>long PKCTRList<T>::GetCount(){abort();return 0;}
CScriptHost::CScriptHost(void* owner) : Owner(owner) {}
CScriptHost::~CScriptHost() {}
void CScriptHost::DeleteMe() { abort(); }
unsigned int CScriptHost::GetAudioDriverCount() { abort(); return 0; }
LHA::CDriver* CScriptHost::GetAudioDriver(unsigned int) { abort(); return 0; }
void CScriptHost::RemoveDeferredTriggerTable() { abort(); }
int CScriptHost::GetDeferredTriggerParams(unsigned int,unsigned int&,unsigned int&) { abort(); return 0; }
bool CScriptHost::SetBinaryLocation(const unsigned short*) { abort(); return false; }
CStreamBankLookup::CStreamBankLookup():PKCTRList<void>(0){}
CSoundEventList::CSoundEventList():PKCTRList<CSoundEvent>(0){}
CSoundEventSet::CSoundEventSet():PKCTRList<CPooledResource>(0){}
void*CStreamBankLookup::FindByKey(const void*key){Locked();MaybeThrow(1);if(this==&Bank->m_samples){++SampleQueries;assert(*(const long*)key==Position);return Mode==1||Mode==2||Mode==4?SampleToken:0;}assert(this==&Bank->m_drivers);++DriverQueries;assert(*(void*const*)key==SampleToken);return Mode==1||Mode==2?DriverToken:0;}
CSoundPosition::CSoundPosition(){Position.X=Position.Y=Position.Z=0.0f;Relative=false;}
CSoundPlayParameters::CSoundPlayParameters()
{
    if (this == &ResidentDriver.m_params) return;
    Locked();
    ExpectedParams = reinterpret_cast<CPKVoiceParams*>(reinterpret_cast<unsigned char*>(this) - 8);
    ++ParamCtor;
}

static void CheckSetter(const CPKVoiceParams* voice, unsigned int bit)
{
    Locked();
    VerifyFields(voice);
    assert((Options.WhichParams & (1u << bit)) && Sequence <= bit && !(ObservedMask & (1u << bit)));
    ObservedMask |= static_cast<unsigned short>(1u << bit);
    Sequence = bit + 1;
}
void CPKVoiceParams::SetGain(float value)
{
    CheckSetter(this, 0);
    assert(value == Options.Params.Gain);
}
void CPKVoiceParams::SetPitch(float value)
{
    CheckSetter(this, 1);
    assert(value == Options.Params.Pitch);
}
void CPKVoiceParams::SetMinDistance(float value)
{
    CheckSetter(this, 2);
    assert(value == Options.Params.MinDist);
}
void CPKVoiceParams::SetMaxDistance(float value)
{
    CheckSetter(this, 3);
    assert(value == Options.Params.MaxDist);
}
void CPKVoiceParams::SetPriority(unsigned int value)
{
    CheckSetter(this, 4);
    assert(value == Options.Params.Priority);
}
void CPKVoiceParams::SetLoopCount(int value)
{
    CheckSetter(this, 5);
    assert(value == Options.Params.LoopCount);
}
void CPKVoiceParams::SetGroup(unsigned int value)
{
    CheckSetter(this, 6);
    assert(value == Options.Params.Group);
}
void CPKVoiceParams::SetInterruptable(bool value)
{
    CheckSetter(this, 7);
    assert(value == Options.Params.Interruptable);
}
void CPKVoiceParams::SetPitchVariation(float value)
{
    CheckSetter(this, 8);
    assert(value == Options.Params.PitchVar);
}
void CPKVoiceParams::SetProbability(float value)
{
    CheckSetter(this, 9);
    assert(value == Options.Params.Probability);
}
void CPKVoiceParams::SetGainFaderSends(unsigned short mask, unsigned short value)
{
    Locked();
    VerifyFields(this);
    if (LiveRequest) assert(this == &LiveRequest->m_params);
    assert(mask == Options.WhichGainSendFaders && value == Options.Params.GainSendFaders);
    assert(Sequence <= 10 && ObservedMask == (Options.WhichParams & 0x3ff));
    Sequence = 11;
    ++Loads;
    MaybeThrow(2);
}
void CPKVoiceParams::SetPitchFaderSends(unsigned short mask, unsigned short value)
{
    Locked();
    assert(this == ExpectedParams && Sequence == 11);
    assert(mask == Options.WhichPitchSendFaders && value == Options.Params.PitchSendFaders);
    Sequence = 12;
}
CSoundEvent* CSoundEventManager::StartEvent(long sample, const CSoundPlayParameters* play, long zero, CDriver* driver, const CPKVoiceParams* params, long* zero2){assert(LockDepth==2 && sample==ResidentDriver.m_sample && play==&ResidentDriver.m_params);assert(this==Manager&&driver==DriverToken&&zero==0&&zero2==0);assert(!LiveRequest&&params==ExpectedParams);CheckLoaded(params);++DriverCalls;return Mode==1?Resident:0;}
long CSoundEventSet::AllocateHandle(CSoundEventManager*manager,long bytes,long padding){Locked();assert(this==&Manager->m_events&&manager==Manager);assert(bytes==(long)(Offset()+Size+Tail())&&padding==Padding);assert(BlockCalls==3);++Allocations;return AllocFail?-1:1;}
void CHandleBasedMemoryPool_012b4098::Lock(long handle){Locked();assert(this==&Manager->m_events.Pool&&handle==1);CHeader*h=Handles[handle];if(!h->Locked){h->Locked=1;++LockCount;}}
void CHandleBasedMemoryPool_012b4098::Unlock(long handle){assert(Cleaning||LockDepth==1);assert(this==&Manager->m_events.Pool&&handle==1);CHeader*h=Handles[handle];if(h->Locked){h->Locked=0;--LockCount;}}
void*CHandleBasedMemoryPool_012b4098::GetPointerFromHandle(long handle){Locked();assert(this==&Manager->m_events.Pool&&handle==1&&LockCount==1);return reinterpret_cast<unsigned char*>(Handles[handle])+sizeof(CHeader);}
long*CPooledResource::GetIndexSlot(){return &m_id;}
void CHandleBasedMemoryPool_012b4098::Free(long handle)
{
    assert(Cleaning || LockDepth == 1);
    assert(this == &Manager->m_events.Pool && !LockCount && handle == 1 && !Area.Header.Locked);
    assert(Released == 1 && LiveRequest && LiveRequest->m_state == 2);
}
unsigned long __fastcall GetStreamBlockOffset(CStreamBlockReader*stream,unsigned long position){unsigned long block=stream->GetBlockSize();return position-(position/block)*block;}
long __fastcall GetStreamBlockTail(CStreamBlockReader*stream,long position,long size){unsigned long used=GetStreamBlockOffset(stream,position)+size;unsigned long block=stream->GetBlockSize();return ((used+block-1)/block)*block-used;}
unsigned long CStreamBlockReader::GetBlockSize(){Locked();assert(this==Stream);++BlockCalls;return BlockSize;}
bool CStreamBlockReader::Read(unsigned long first,unsigned long count,unsigned long bytes,void*buffer,CPooledResource*request,long owner){Locked();assert(this==Stream&&request==LiveRequest&&owner==Owner);assert(first==(unsigned long)Position/BlockSize);assert(count==(Offset()+Size+Tail())/BlockSize&&bytes==Offset()+Size);assert(buffer==Area.Data&&Area.Header.Locked==1&&Manager->m_events.Pool.LockCount==1);assert(Activated==1&&BlockCalls==5);++ReadCalls;MaybeThrow(3);return ReadResult!=0;}
static void CleanRequest(){if(LiveRequest){Cleaning=true;Manager->m_events.Pool.Unlock(1);if(LiveRequest->m_state)LiveRequest->Release(Manager);delete LiveRequest;Cleaning=false;}}
static void SetOptions(unsigned int variant)
{
    ObservedMask = Sequence = 0;
    Options.EmitterId = 0xff00a4u + variant;
    Options.UserData = 0x31415926u ^ variant;
    Options.Gain = 0.25f + (variant % 19) / 8.0f;
    Options.Pitch = 0.5f + (variant % 23) / 4.0f;
    Options.Is3D = (variant & 1) != 0;
    Options.HeadRelative = (variant & 2) != 0;
    Options.Pos.X = 5.0f * variant;
    Options.Pos.Y = -1.0f - variant;
    Options.Pos.Z = variant / 8.0f;
    Options.Pan = (int(variant % 17) - 8) / 8.0f;
    Options.WhichCallbacks = static_cast<unsigned short>(0x5a5a ^ variant);
    Options.WhichParams = static_cast<unsigned short>(0x8800 | (variant & 0x3ff));
    Options.WhichGainSendFaders = static_cast<unsigned short>(0xb340 + variant);
    Options.WhichPitchSendFaders = static_cast<unsigned short>(0xc32f - variant);
    Options.Params.Gain = 4.5f + (variant % 11);
    Options.Params.Pitch = 2.75f - (variant % 7);
    Options.Params.PitchVar = (variant % 13) / 4.0f;
    Options.Params.MinDist = 1.25f + (variant % 17);
    Options.Params.MaxDist = 13.5f + (variant % 31);
    Options.Params.Priority = 3 + variant % 9;
    Options.Params.LoopCount = int(variant % 7) - 1;
    Options.Params.Group = 7 + variant % 19;
    Options.Params.Interruptable = (variant & 4) != 0;
    Options.Params.Probability = (variant % 9) / 8.0f;
    Options.Params.GainSendFaders = static_cast<unsigned short>(0x1357 ^ variant);
    Options.Params.PitchSendFaders = static_cast<unsigned short>(0x2468 ^ variant);
}
static void TestAllOverrideMasks()
{
    Mode = 0;
    LiveRequest = 0;
    ThrowAt = 0;
    Cleaning = false;
    LockDepth = 1;
    for (unsigned int mask = 0; mask < 1024; ++mask) {
        CPKVoiceParams voice;
        ExpectedParams = &voice;
        Loads = 0;
        SetOptions(mask);
        voice.Load(Options);
        CheckLoaded(&voice);
    }
    LockDepth = 0;
    puts("00c27c10_TEST PASS 1024 override masks");
}
static void Run(int mode,int allocfail,int read,long position,unsigned long size,unsigned long block,long padding,long id,long owner,int throwat){
 CSoundEventManager manager;CScriptHost bank(0);CStreamBlockReader stream;CSoundEvent resident;
 Manager=&manager;Bank=&bank;Stream=&stream;Resident=&resident;LiveRequest=0;
 ResidentDriver.m_sample=(long)(position+size); Mode=mode;AllocFail=allocfail;ReadResult=read;Position=position;Size=size;BlockSize=block;Padding=padding;FirstID=id;Owner=owner;ThrowAt=throwat;Cleaning=false;
 LockDepth=Enters=Leaves=ParamCtor=Loads=Allocations=Created=Destroyed=Activated=Released=ReadCalls=BlockCalls=SampleQueries=DriverQueries=DriverCalls=0;
 static unsigned int variant;
 SetOptions(variant++);
 memset(&Area,0,sizeof(Area));Handles[0]=0;Handles[1]=&Area.Header;manager.m_events.Pool.Handles._Myfirst=Handles;manager.m_events.Pool.Handles._Mylast=Handles+2;manager.m_events.Pool.Handles._Myend=Handles+2;manager.m_events.Pool.LockCount=0;
 manager.StreamOwner=owner;manager.m_nextId=id;bank.m_pStream=mode==0?0:&stream;bank.HighestPriority=padding;resident.Index=1729;
#ifdef _MSC_VER
 assert((char*)&manager.ListenerPosition-(char*)&manager==8&&(char*)&manager.ListenerFront-(char*)&manager==20&&(char*)&manager.ListenerTop-(char*)&manager==32);assert((char*)&manager.ListenerValid-(char*)&manager==0x885);
 assert(sizeof(CPooledResource)==0x78&&sizeof(CPKVoiceParams)==0x50);assert((char*)&manager.m_events-(char*)&manager==0x2c);assert((char*)&manager.m_events.Pool-(char*)&manager==0x360);assert((char*)&manager.StreamOwner-(char*)&manager==0x7b8);assert((char*)&manager.m_nextId-(char*)&manager==0x88c);assert((char*)&bank.m_samples-(char*)&bank==0x38&&(char*)&bank.m_drivers-(char*)&bank==0x50);
#endif
 long result=-999;
#if !defined(_MSC_VER) || defined(_CPPUNWIND)
 try{result=manager.PlayEvent(bank,position,size,Options);}catch(int n){assert(n==throwat);assert(LockDepth==0&&Enters==1&&Leaves==1);if(n==1)assert(!Created);if(n==2)assert(Loads==1);if(n==3)assert(ReadCalls==1&&Created==1&&Destroyed==0);CleanRequest();assert(!LiveRequest&&Created==Destroyed&&manager.m_events.Pool.LockCount==0);return;}
#else
 result=manager.PlayEvent(bank,position,size,Options);
#endif
 assert(!throwat);assert(LockDepth==0 && Enters==(mode==1||mode==2?2:1) && Leaves==Enters);assert(bank.m_pStream==(mode==0?0:&stream)&&bank.HighestPriority==padding&&manager.StreamOwner==owner);
 if(mode==0){assert(result==-1&&!SampleQueries&&!ParamCtor&&!Allocations&&!Created&&!BlockCalls&&manager.m_nextId==id);}
 else if(mode==1||mode==2){assert(result==(mode==1?1729:-1));assert(SampleQueries==1&&DriverQueries==1&&DriverCalls==1&&ParamCtor==1&&Loads==1);assert(!Allocations&&!Created&&!ReadCalls&&!BlockCalls&&manager.m_nextId==id);}
 else {assert(SampleQueries==1&&DriverQueries==(mode==4?1:0)&&!DriverCalls&&Allocations==1);if(allocfail){assert(result==-1&&!Created&&!Loads&&BlockCalls==3&&manager.m_nextId==id);}else{assert(result==(read?id:-1));assert(manager.m_nextId==id+1&&Created==1&&ParamCtor==1&&Loads==1&&ReadCalls==1&&Activated==1);assert(Destroyed==(read?0:1)&&Released==(read?0:1));assert(manager.m_events.Pool.LockCount==(read?1:0)&&Area.Header.Locked==(read?1:0));if(read)assert(LiveRequest&&*LiveRequest->GetIndexSlot()==id);}}
 CleanRequest();assert(!LiveRequest&&Created==Destroyed&&manager.m_events.Pool.LockCount==0&&Area.Header.Locked==0);
}
int main(){TestAllOverrideMasks();unsigned long positions[]={0,1,7,32,129},sizes[]={0,1,4,31},blocks[]={1,4,16};long paddings[]={0,3},ids[]={0,31},owners[]={-1,77};long count=0;
 for(int mode=0;mode<5;++mode)for(int alloc=0;alloc<2;++alloc)for(int read=0;read<2;++read)for(int p=0;p<5;++p)for(int s=0;s<4;++s)for(int b=0;b<3;++b)for(int pad=0;pad<2;++pad)for(int id=0;id<2;++id)for(int owner=0;owner<2;++owner){Run(mode,alloc,read,positions[p],sizes[s],blocks[b],paddings[pad],ids[id],owners[owner],0);++count;}
#if !defined(_MSC_VER) || defined(_CPPUNWIND)
 for(int n=1;n<=3;++n) Run(3,0,1,7,31,4,3,31,77,n);
 puts("Native exceptions PASS 3");
 assert(count==9600);puts("00c12e50_TEST PASS");
#else
 assert(count==9600);puts("00c12e50_TEST PASS");
#endif
 return 0;}
