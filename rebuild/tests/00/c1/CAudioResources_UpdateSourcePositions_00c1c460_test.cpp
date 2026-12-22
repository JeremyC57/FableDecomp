// 01212472 positional-source update full-body real-object behavior test
// Flags: none
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifndef _MSC_VER
#define __fastcall
#define __cdecl
#define __stdcall
#define __declspec(x)
#define __int64 long long
#define FABLE_PORTABLE
#endif
#define FABLE_RETAIL_PASS23_HOST_TEST_ABI
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_CODA_COPY_BODY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_CODA_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_OUTOFLINE
#include "libpk/SoundPosition.h"
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"

// The constructor and timer slot are outside the tested update.
CAudioResources::CAudioResources(void* owner, void*) : PManager(static_cast<CSoundEventManager*>(owner)) {}
void CAudioResources::Tick() { abort(); }

#include "../tests/00/c1/PositionalAudioManagerFixture.inc"

static CAudioResources*World;
static CSoundEventManager*Manager;
static CCodaPlayback*Slots;
static unsigned long SlotCount;
static int Depth,Enters,Leaves,PoolCalls,HolderCalls,Copies,APICalls,InverseCalls,CrossCalls,DotCalls,SwapCalls,Tails,ThrowAt;
static unsigned long LastIndex,ExpectedIndices[8],ExpectedCount;
static C3DVector ExpectedPositions[8];
static void ThrowIf(int n){
 if (ThrowAt==n) throw n;
}
static C3DVector V(float x,float y,float z){C3DVector v;v.X=x;v.Y=y;v.Z=z;return v;}
static C3DVector Swizzle(const C3DVector&v){return V(v.X,v.Z,v.Y);}
static C3DVector CrossValue(const C3DVector&a,const C3DVector&b){return V(a.Y*b.Z-a.Z*b.Y,a.Z*b.X-a.X*b.Z,a.X*b.Y-a.Y*b.X);}
static float DotValue(const C3DVector&a,const C3DVector&b){return a.X*b.X+a.Y*b.Y+a.Z*b.Z;}
static void Equal(const C3DVector&a,const C3DVector&b){assert(a.X==b.X&&a.Y==b.Y&&a.Z==b.Z);}
PKCCriticalSection::PKCCriticalSection(){}PKCCriticalSection::~PKCCriticalSection(){}
void PKCCriticalSection::Enter(){assert(Depth==0);++Depth;++Enters;}
void PKCCriticalSection::Leave(){assert(Depth==1);--Depth;++Leaves;}
PKCCriticalSection g_soundLock;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection*p):m_pSection(p),m_tick(0){assert(p==&g_soundLock);p->Enter();}
PKCProtectionInstance::~PKCProtectionInstance(){assert(m_pSection==&g_soundLock);m_pSection->Leave();}
CSoundPosition::CSoundPosition():Relative(false){Position.X=Position.Y=Position.Z=0;}
CSoundPosition CQuadHolder::GetValue()const{assert(Depth==1&&LastIndex<SlotCount);assert(this==&Slots[LastIndex].PEvent->PositionHolder);++HolderCalls;return Value;}
C3DVector __fastcall SwapYZ(const C3DVector&p){++SwapCalls;if(Depth==0)assert(&p==&Manager->ListenerPosition||&p==&Manager->ListenerFront||&p==&Manager->ListenerTop);return Swizzle(p);}
const C3DVector C3DVector::Cross(const C3DVector&v)const{assert(Depth==0);++CrossCalls;return CrossValue(*this,v);}
float C3DVector::DotProduct(const C3DVector&v)const{assert(Depth==0);++DotCalls;return DotValue(*this,v);}
#ifndef FABLE_RETAIL_C3DVECTOR_LIBPK_CODA_COPY_BODY_PASS23
_CVECTOR C3DVector::Copy()const{assert(Depth==1);++Copies;CVECTOR v;v.x=X;v.y=Y;v.z=Z;return v;}
#endif
void FABLE_FASTCALL InvertMatrix3x4(CMatrix3x4*out,const CMatrix3x4&m){assert(Depth==0);++InverseCalls;ThrowIf(1);
 C3DVector p=Swizzle(Manager->ListenerPosition),f=Swizzle(Manager->ListenerFront),t=Swizzle(Manager->ListenerTop),r=CrossValue(t,f);
 float got[]={m.E11,m.E12,m.E13,m.E21,m.E22,m.E23,m.E31,m.E32,m.E33,m.E41,m.E42,m.E43};
 float expected[]={r.X,t.X,f.X,r.Y,t.Y,f.Y,r.Z,t.Z,f.Z,-DotValue(r,p),-DotValue(t,p),-DotValue(f,p)};
 for(int i=0;i<12;++i)assert(got[i]==expected[i]);
 out->E11=r.X;out->E12=r.Y;out->E13=r.Z;out->E21=t.X;out->E22=t.Y;out->E23=t.Z;out->E31=f.X;out->E32=f.Y;out->E33=f.Z;out->E41=p.X;out->E42=p.Y;out->E43=p.Z;
}
extern "C" void __stdcall CODA_3DSourceSetPosition(CHANDLE handle,const CVECTOR*position){assert(Depth==1);assert(APICalls<(int)ExpectedCount);unsigned long i=ExpectedIndices[APICalls];assert(handle==Slots[i].m_pSource);assert(position->x==ExpectedPositions[APICalls].X&&position->y==ExpectedPositions[APICalls].Y&&position->z==ExpectedPositions[APICalls].Z);++APICalls;ThrowIf(2);}
extern "C" void __stdcall CODA_Commit(){assert(Depth==0);++Tails;ThrowIf(4);}
template<class T>T*PKCFrallocStatic<T>::Get(unsigned long i){assert(Depth==1&&i<SlotCount);assert((void*)this==(void*)&Manager->m_events.Playbacks);assert(i==(unsigned long)PoolCalls);++PoolCalls;ThrowIf(3);LastIndex=i;return m_pData+i;}
template CCodaPlayback* PKCFrallocStatic<CCodaPlayback>::Get(unsigned long);
static C3DVector Oracle(const CSoundPosition&event){
 C3DVector source=Swizzle(event.Position),p=Swizzle(Manager->ListenerPosition),front=Swizzle(Manager->ListenerFront),top=Swizzle(Manager->ListenerTop),right=CrossValue(top,front);
 if(event.Relative)return V(p.X+right.X*source.X+top.X*source.Y+front.X*source.Z,p.Y+right.Y*source.X+top.Y*source.Y+front.Y*source.Z,p.Z+right.Z*source.X+top.Z*source.Y+front.Z*source.Z);
 // Reflect only the half-space behind the listener, avoiding the production's two matrix transforms.
 C3DVector delta=V(source.X-p.X,source.Y-p.Y,source.Z-p.Z);float distance=DotValue(delta,front);if(distance<0)return V(source.X-2*distance*front.X,source.Y-2*distance*front.Y,source.Z-2*distance*front.Z);return source;
}
static void Run(bool enabled,bool valid,unsigned long count,int frame,int seed,int pattern,int throwat){
 CSoundEventManager manager;CAudioResources world(&manager,0);CCodaPlayback slots[8];CSoundEvent events[8];long opaqueHandles[8];
 World=&world;Manager=&manager;Slots=slots;SlotCount=count;ThrowAt=throwat;Depth=Enters=Leaves=PoolCalls=HolderCalls=Copies=APICalls=InverseCalls=CrossCalls=DotCalls=SwapCalls=Tails=0;ExpectedCount=0;LastIndex=0;
 world.PManager=&manager;world.Headphones=true;world.SourcePositionsEnabled=enabled;manager.HemisphereMirroringEnabled=valid;manager.ListenerPosition=V((float)(seed-2),(float)(seed+1),(float)(1-seed));
 C3DVector axes[]={V(1,0,0),V(-1,0,0),V(0,1,0),V(0,-1,0),V(0,0,1),V(0,0,-1)};
 manager.ListenerFront=axes[frame];manager.ListenerTop=axes[frame<2?4:frame<4?0:2];manager.m_events.Playbacks.m_count=count;manager.m_events.Playbacks.m_pData=slots;
 for(unsigned long i=0;i<8;++i){int flags=(pattern+(int)i)%8;slots[i].PEvent=(flags&1)?&events[i]:0;events[i].PPlayingData=(flags&2)?(void*)&opaqueHandles[i]:0;slots[i].m_b3D=(flags&4)!=0;slots[i].m_pSource=&opaqueHandles[i];events[i].PositionHolder.Value.Position=V((float)((int)i*3-seed*4),(float)(seed*5-(int)i),(float)((int)i*2-seed*3));events[i].PositionHolder.Value.Relative=((seed+(int)i)&1)!=0;
  if(i<count&&slots[i].PEvent&&events[i].PPlayingData&&slots[i].m_b3D){ExpectedIndices[ExpectedCount]=i;ExpectedPositions[ExpectedCount]=Oracle(events[i].PositionHolder.Value);++ExpectedCount;}
 }
#ifdef _MSC_VER
 assert(sizeof(CCodaPlayback)==0x2c&&sizeof(CSoundPosition)==16);assert((char*)&manager.ListenerPosition-(char*)&manager==8);assert((char*)&manager.ListenerFront-(char*)&manager==0x14);assert((char*)&manager.ListenerTop-(char*)&manager==0x20);assert((char*)&manager.m_events.Playbacks-(char*)&manager==0x224);assert((char*)&manager.HemisphereMirroringEnabled-(char*)&manager==0x885);assert((char*)&events[0].PositionHolder-(char*)&events[0]==0x38);assert((char*)&events[0].PPlayingData-(char*)&events[0]==0x48);
#endif
 try { world.UpdateSourcePositions(); }
 catch(int n) {
     assert(n==throwat && Depth==0);
     assert(Enters==int(n!=1) && Leaves==int(n!=1));
     assert(Tails==int(n==4));
     if(n==2) assert(APICalls==1);
     if(n==3) assert(PoolCalls==1 && APICalls==0);
     if(n==4) assert(APICalls==(int)ExpectedCount);
     return;
 }
 assert(!throwat&&Depth==0&&Tails==1&&world.PManager==&manager&&world.Headphones&&world.SourcePositionsEnabled==enabled&&manager.HemisphereMirroringEnabled==valid&&manager.m_events.Playbacks.m_count==count);
 if(enabled&&valid){assert(Enters==1&&Leaves==1&&PoolCalls==(int)count&&HolderCalls==(int)ExpectedCount&&APICalls==(int)ExpectedCount);assert(InverseCalls==1&&CrossCalls==1&&DotCalls==3&&SwapCalls==3+(int)ExpectedCount);}
 else assert(!Enters&&!Leaves&&!PoolCalls&&!HolderCalls&&!Copies&&!APICalls&&!InverseCalls&&!CrossCalls&&!DotCalls&&!SwapCalls);
}
int main(){unsigned long counts[]={0,1,3,4,7,8};long cases=0;for(int e=0;e<2;++e)for(int v=0;v<2;++v)for(int c=0;c<6;++c)for(int f=0;f<6;++f)for(int seed=0;seed<7;++seed)for(int p=0;p<8;++p){Run(e!=0,v!=0,counts[c],f,seed,p,0);++cases;}assert(cases==8064);
 for(int frame=0;frame<6;++frame) for(int seed=0;seed<7;++seed)
     for(int point=1;point<=4;++point) Run(true,true,8,frame,seed,7,point);
 puts("01212472_TEST PASS 168 exceptions");
 puts("00c1c460_TEST PASS 8064");return 0;}
// The playbacks are plain storage here: the update reads fields and calls no member of the class.
CCodaPlayback::CCodaPlayback(){}
CCodaPlayback::~CCodaPlayback(){}
void CCodaPlayback::SetSourceProperty20(float){abort();}
void CCodaPlayback::SetVolume(CPanel*,float){abort();}
void CCodaPlayback::GetPlayProgress(CPanel*,SPlayProgress*){abort();}
void CCodaPlayback::ResetLoopCount(){abort();}
void CCodaPlayback::ResetPlayback(){abort();}
void CCodaPlayback::Finish(){abort();}
void CCodaPlayback::SetSourcePropertyFC(float){abort();}
void CCodaPlayback::SetPosition(const C3DVector&){abort();}
