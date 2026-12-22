// Leaf: ?Configure@BufferState@@QAE_NPBUConfiguration@@@Z
// 00c6a8b0 catalog BeginScript/CQ_GuildTrainingSkillScript is generated, unverified.
// Vendor naming wave V1 (one address, one name): 0x00C75000 ?Detach@CStereoDelayLine@@QAEXXZ (was ?Reset@ResetState@@QAEXXZ); superseded by NF109 below
// Vendor naming (NF109, q11607): the +0x25c member is the shared-header GameCODA 2.10 CFloatDiffuser (CodeView CFloatReverbDspEngine::m_diffuser; was the local
//   CStereoDelayLine / CDelayLine stand-ins): binds ?Release@CFloatDiffuser@@QAEXXZ 0x00C75000 (SDK CodeView spellings; see those rows).
// Inferred BufferState::Configure: compare cached6 configuration words, reset scratch,
// release old allocation, copy10 words, query output size, allocate16-aligned storage,
// build it and mark ready. All names are descriptive; no recovered owner/header available.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CFLOATDIFFUSER_RELEASE
#include "engine/CReverbDspProcessor.h"   // m_pDSP 0x0143CCDC, m_iDSP_ResourceCount 0x0143CCE0 (GameCODA 2.10)
#include "engine/CFloatDiffuser.h"
struct Configuration {unsigned long Ignored,A,B,C,D,E,F,G,H,I,J;};
#include "engine/CodaMemory.h"   // 0x00C3C370 CodaFree (the GameCODA SDK Memory.obj name the target row defines; C linkage)
void* __cdecl AllocateStorage(unsigned long); //00c3c360
struct BufferState : public CReverbDspProcessor {   // the processor derives from the DSP base, whose shared kernels it uses
 unsigned char BeforeCurrent[0x14];int Current;unsigned char BeforeSaved[4];int Saved;
 unsigned char BeforeConfig[8];unsigned long A,B,C,D,E,F,G,H,I,J;
 unsigned char BeforeReset[0x25c-0x54];CFloatDiffuser Scratch;void* Allocation;void* Aligned;
 unsigned char BeforeReady[0x294-0x288];bool Ready;
 bool ReallocateStateBuffers(); //00c775e0; inferred name: reallocates3 equal zeroed byte buffers
 void Build(const Configuration*,void*,unsigned long*); //00c6a460
 bool Configure(const Configuration*);
};
bool BufferState::Configure(const Configuration* in){
 if(m_iDSP_ResourceCount>0&&in->B==B&&in->A==A&&in->C==C&&in->D==D&&in->E==E&&in->F==F)return true;
 Ready=false;Scratch.Release();if(Allocation){CodaFree(Allocation);Allocation=0;}
 A=in->A;B=in->B;C=in->C;D=in->D;E=in->E;F=in->F;G=in->G;H=in->H;I=in->I;J=in->J;
 m_pDSP->Type();
 if(!ReallocateStateBuffers())return false;
 unsigned long size=0;Build(in,0,&size);Allocation=AllocateStorage(size+15);
 if(!Allocation)return false;
 Aligned=(void*)(((unsigned long)Allocation+15)&~15UL);Build(in,Aligned,&size);
 Saved=Current;Current=-1;Ready=true;return true;
}