import os,re,glob
L=os.environ['L']; T=L+'/v12/mix'; H=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/src/compiled/'
def path(a): f=glob.glob(H+'%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)); assert len(f)==1; return f[0]
def old(a): return open(path(a),encoding='latin1',newline='').read().replace('\r\n','\n')
def body(a,sig):
    c=old(a); i=c.index(sig); return c[i+len(sig):].strip('\n')+'\n'
SW='#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23\n#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME\n'
INC='#include "rebuild_abi.h"\n#include "engine/CSalMixer.h"\n'
ID='CodaObjectBase'
def nm(t,s): return 'one source, the GameCODA SDK 2.10 (CODAApi.lib, %s); the class table %s holds this function in slot %s.'%('%s',t,s)
TB={'M':'0x012B8F38','L':'0x012B5BE0','X':'0x012B5D40','S':'0x012B5DE0'}
CL={'M':'CSalMixer','L':'CSalMixerLimiter','X':'CSalMixerLimiterMMX','S':'CSalMixerLimiterSSE2'}
OBJ={'M':'SalMixer.obj','L':'SalMixerLimiter.obj','X':'SalMixerLimiterMMX.obj','S':'SalMixerLimiterSSE2.obj'}
def keep(a):   # comment lines of HEAD that stay: byte facts and the retail-asm proof
    r=[]
    for l in old(a).split('\n'):
        if l.startswith(('// Retail-asm:','// Helper (2026-11-05','//   no asm of its own','// Flags:')): r.append(l)
        elif re.match(r'// (Retail bytes|Retail):',l): r.append(l)
    return ''.join(x+'\n' for x in r)
R={}
def slot(a,c,s,method,mang,what,code,extra='',pre=SW):
    n=CL[c]; leaf='?%s@%s@@UAE%s'%(method,n,mang)
    R[a]='// %s::%s -- %s\n// Leaf: %s\n// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class %s); the class table %s holds this function in slot %d.\n%s%s%s%s\n%s'%(n,method,what,leaf,n,TB[c],s,keep(a),pre,INC,extra,code)
loop=lambda sig: sig
F='#include "libpk/FtoL.h"\n'
slot('00c59240','M',1,'Reset','XXZ','nothing to reset in the plain mixer','void CSalMixer::Reset()\n{\n}\n')
slot('00c57f00','M',2,'MixFrameClear','XXZ','zeroes the 128-sample plane of every output channel','void CSalMixer::MixFrameClear()\n{\n    memset(m_mixBufs[0], 0, m_nOutputChannels << 9);\n}\n','#include <string.h>\n')
slot('00c580c0','M',3,'MixFrame','XPBFPAHG@Z','adds 128 samples of 16 bits, scaled by a gain of 1.15','void CSalMixer::MixFrame(const short* pInput, int* pOutput, unsigned short gain)\n{\n    for (int i = 0; i < 128; ++i)\n        pOutput[i] += (pInput[i] * gain) >> 15;\n}\n')
slot('00c58040','M',4,'MixFrame','XPBHPAHG@Z','adds 128 samples of 32 bits, scaled by a gain of 1.15','void CSalMixer::MixFrame(const int* pInput, int* pOutput, unsigned short gain)\n{\n    for (int i = 0; i < 128; ++i)\n        pOutput[i] += (pInput[i] * gain) >> 15;\n}\n')
slot('00c58000','M',5,'MixFrame','XPBHPAH@Z','adds 128 samples of 32 bits','void CSalMixer::MixFrame(const int* pInput, int* pOutput)\n{\n    for (int i = 0; i < 128; ++i)\n        pOutput[i] += pInput[i];\n}\n')
slot('00c57fc0','M',6,'MixFrame','XPBMPAHM@Z','adds 128 float samples, scaled by a float gain','void CSalMixer::MixFrame(const float* pInput, int* pOutput, float gain)\n{\n    for (int i = 0; i < 128; ++i)\n        pOutput[i] += FtoL(pInput[i] * gain);\n}\n',F)
slot('00c57f60','M',7,'MixFrame','XPBMPAHG@Z','adds 128 float samples, scaled by a gain of 1.15','void CSalMixer::MixFrame(const float* pInput, int* pOutput, unsigned short gain)\n{\n    float scale = gain * (1.0f / 32768.0f);\n    for (int i = 0; i < 128; ++i)\n        pOutput[i] += FtoL(scale * pInput[i]);\n}\n',F)
slot('00c57f20','M',8,'MixFrame','XPBMPAH@Z','adds 128 float samples','void CSalMixer::MixFrame(const float* pInput, int* pOutput)\n{\n    for (int i = 0; i < 128; ++i)\n        pOutput[i] += FtoL(pInput[i]);\n}\n',F)
slot('00c58140','M',9,'MixFrameFade','XPBFPAHGF@Z','adds 128 samples of 16 bits with a gain that moves by a step per sample','void CSalMixer::MixFrameFade(const short* pInput, int* pOutput, unsigned short gain, short step)\n{\n    for (int i = 0; i < 128; ++i) {\n        pOutput[i] += (pInput[i] * gain) >> 15;\n        gain += step;\n    }\n}\n')
slot('00c3f000','L',1,'Reset','XXZ','resets the six limiters','void CSalMixerLimiter::Reset()\n{\n    for (int i = 0; i < 6; ++i)\n        m_limiter[i].Reset();\n}\n')
slot('00c591c0','L',10,'GetFrame','XPAFI@Z','runs one channel plane through its limiter into the interleaved 16-bit output','void CSalMixerLimiter::GetFrame(short* pOutput, unsigned int channel)\n{\n    m_limiter[channel].ProcessFrame(pOutput, m_nOutputChannels, m_mixBufs[channel], m_headroomBits);\n}\n')
slot('00c5c050','X',2,'MixFrameClear','XXZ','zeroes the 128-sample plane of every output channel; also slot 2 of the SSE2 mixer (0x012B5DE0)','void CSalMixerLimiterMMX::MixFrameClear()\n{\n    memset(m_mixBufs[0], 0, m_nOutputChannels << 9);\n}\n','#include <string.h>\n')
slot('00c5c070','X',3,'MixFrame','XPBFPAHG@Z','sixteen blocks of eight 16-bit samples through the MMX kernel','void CSalMixerLimiterMMX::MixFrame(const short* pInput, int* pOutput, unsigned short gain)\n{\n    ScaleAccumulate16MMX_00c5be20(pInput, 16, reinterpret_cast<long*>(pOutput), gain);\n}\n','void __cdecl ScaleAccumulate16MMX_00c5be20(const short* src, unsigned long count, long* dst, short gain);   // 0x00C5BE20\n')
slot('00c5d510','S',3,'MixFrame','XPBFPAHG@Z','sixteen blocks of eight 16-bit samples through the SSE2 kernel','void CSalMixerLimiterSSE2::MixFrame(const short* pInput, int* pOutput, unsigned short gain)\n{\n    Row00c5d150::ScaleAccumulate16(pInput, 16, reinterpret_cast<long*>(pOutput), gain);\n}\n','namespace Row00c5d150 { void __cdecl ScaleAccumulate16(const short* src, unsigned long count, long* dst, short gain); }   // 0x00C5D150\n')
slot('00c5d490','S',8,'MixFrame','XPBMPAH@Z','128 float samples through the SSE2 kernel','void CSalMixerLimiterSSE2::MixFrame(const float* pInput, int* pOutput)\n{\n    AccumulateFloatBlockSSE2(pInput, reinterpret_cast<long*>(pOutput));\n}\n','void AccumulateFloatBlockSSE2(float const*, long*);   // 0x00C5D2E0\n')
slot('00c5d4b0','S',5,'MixFrame','XPBHPAH@Z','adds 128 samples of 32 bits with SSE2 (the object is not used)','void CSalMixerLimiterSSE2::MixFrame(const int* pInput, int* pOutput)\n{\n    LIBPK_SSE2_ADD_INT128_BLOCK(pInput, pOutput);\n}\n','#include "libpk/MixKernelsSIMD.h"\n')
def ramp(a,c,fn):
    t=old(a); i=t.index('#include "libpk/MixKernelsSIMD.h"'); j=t.index('class CMixBuffer {'); n=CL[c]
    k='\n'.join(l for l in t[i:j].split('\n'))
    slot(a,c,9,'MixFrameFade','XPBFPAHGF@Z','sixteen blocks of eight 16-bit samples with a gain ramp, through the kernel in this file','void %s::MixFrameFade(const short* pInput, int* pOutput, unsigned short gain, short step)\n{\n    %s(pInput, 16, reinterpret_cast<long*>(pOutput), gain, step);\n}\n'%(n,fn),k.rstrip('\n')+'\n')
ramp('00c5c090','X','SalMixerMMX::mmxMixFade'); ramp('00c5d530','S','ScaleAccumulate16Ramp')
ND='// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class %s); %s\n'
def own(a,leaf,first,cls,why,code,sw=SW,extra=''): R[a]='// %s\n// Leaf: %s\n%s%s%s%s%s\n%s'%(first,leaf,ND%(cls,why),keep(a),sw,INC,extra,code)
OB='#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR\n'
own('00c591f0','??0CSalMixer@@QAE@XZ','CSalMixer::CSalMixer() -- one headroom bit, no output channel yet, and the six 128-sample planes in the 16-byte aligned part of the own buffer','CSalMixer','the constructor stores the class table 0x012B8F38.','''CSalMixer::CSalMixer() : m_headroomBits(1), m_nOutputChannels(0)
{
    int* p = (int*)(((unsigned long)m_buffer + 15) & ~15);
    for (int i = 0; i < 6; ++i)
        m_mixBufs[i] = p + 128 * i;
}
''')
own('00c57ef0','??1CSalMixer@@UAE@XZ','CSalMixer::~CSalMixer() -- nothing to release; the store left is that of the inline base destructor (0x012B5868)','CSalMixer','called by the deleting destructor in slot 0 of 0x012B8F38.','CSalMixer::~CSalMixer()\n{\n}\n',OB+SW)
own('00c3efa0','??0CSalMixerLimiter@@QAE@XZ','CSalMixerLimiter::CSalMixerLimiter() -- EH-framed: the mixer base and the six limiters (__ehvec_ctor); the implicit destructor and the deleting destructor of the class are written by the same file','CSalMixerLimiter','the constructor stores the class table 0x012B5BE0.','CSalMixerLimiter::CSalMixerLimiter()\n{\n}\n')
own('00c59570','??0CSalLimiter@@QAE@XZ','CSalLimiter::CSalLimiter() -- clears the 88-sample delay line, its cursor and the state; the destructor stands in the same file, so the deleting destructor expands it as in Fable.exe','CSalLimiter','the constructor stores the class table 0x012B8F64.','''CSalLimiter::~CSalLimiter()
{
}

CSalLimiter::CSalLimiter()
{
    memset(m_buffer, 0, sizeof(m_buffer));
    m_cursor = 0;
    m_state = LIMITER_STATE_INACTIVE;
}
''',extra='#include <string.h>\n')
own('00c592d0','?Reset@CSalLimiter@@QAEXXZ','CSalLimiter::Reset() -- clears the delay line, its cursor and the state','CSalLimiter','called for each of the six limiters by CSalMixerLimiter::Reset 0x00C3F000.','''void CSalLimiter::Reset()
{
    memset(m_buffer, 0, sizeof(m_buffer));
    m_cursor = 0;
    m_state = LIMITER_STATE_INACTIVE;
}
''',extra='#include <string.h>\n')
def ren(t):
    for x,y in (('m_delay','m_buffer'),('m_writeIndex','m_cursor'),('m_peak','m_fMagnitudePeak'),('m_envelope','m_fMagnitudeTrackerValue'),('m_holdCount','m_magnitudeCount'),('m_releaseCount','m_warmupCount'),('UpdateEnvelope','ProcessAGCSample'),('m_state = 0','m_state = LIMITER_STATE_INACTIVE'),('m_state = 1','m_state = LIMITER_STATE_WARM_UP'),('m_state = 2','m_state = LIMITER_STATE_ACTIVE'),('m_state == 0','m_state == LIMITER_STATE_INACTIVE'),('m_state == 1','m_state == LIMITER_STATE_WARM_UP'),('m_state == 2','m_state == LIMITER_STATE_ACTIVE')): t=t.replace(x,y)
    return t
own('00c592f0','?ProcessAGCSample@CSalLimiter@@AAEXXZ','CSalLimiter::ProcessAGCSample() -- follows the magnitude of the sample 44 entries back in the delay line: holds the largest one for up to 44 samples, moves the tracker towards it, and ends the active state when the tracker is back at full scale','CSalLimiter','called by ProcessFrame 0x00C593C0 only.','void CSalLimiter::ProcessAGCSample()\n'+ren(body('00c592f0','void CLimiter::UpdateEnvelope()\n')))
own('00c593c0','?ProcessFrame@CSalLimiter@@QAEXPAFIPBHI@Z','CSalLimiter::ProcessFrame(pOutput, nTotalChannels, pInput, headroomBits) -- 128 samples of one plane through the 88-entry delay line into the interleaved 16-bit output: saturated while inactive or warming up, scaled by 32767 / tracker while active','CSalLimiter','called by CSalMixerLimiter::GetFrame 0x00C591C0.','void CSalLimiter::ProcessFrame(short* out, unsigned int stride, const int* src, unsigned int shift)\n'+ren(body('00c593c0','void CLimiter::Process(short* out, unsigned long stride, const long* src, long shift)\n')),extra=F)
def thin(a,leaf,first,par,why):
    p=path(par).split('src/compiled/')[1]
    R[a]='// %s\n// Leaf: %s\n// Name: %s\n#include "../src/compiled/%s"\n'%(first,leaf,why,p)
CG='compiler-generated; the class as in the parent file (one source, the GameCODA SDK 2.10).'
thin('00c59250','??_GCSalMixer@@UAEPAXI@Z','CSalMixer deleting destructor (slot 0 of 0x012B8F38), written by the file of the constructor','00c591f0',CG)
thin('00c3f030','??1CSalMixerLimiter@@UAE@XZ','CSalMixerLimiter::~CSalMixerLimiter() -- the implicit destructor: the six limiters, then the mixer base; written by the file of the constructor','00c3efa0',CG)
thin('00c3f090','??_GCSalMixerLimiter@@UAEPAXI@Z','CSalMixerLimiter deleting destructor (slot 0 of 0x012B5BE0), written by the file of the constructor','00c3efa0',CG)
thin('00c592c0','??1CSalLimiter@@UAE@XZ','CSalLimiter::~CSalLimiter() -- nothing to release; stands in the file of the constructor','00c59570','one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalLimiter); __ehvec_dtor takes its address in 0x00C3EFA0 and 0x00C3F030.')
thin('00c595a0','??_GCSalLimiter@@UAEPAXI@Z','CSalLimiter deleting destructor (slot 0 of 0x012B8F64), written by the file of the constructor','00c59570',CG)
for c,k,g,d,t in (('CSalMixerLimiterMMX','00c3f660','00c3f690','00c3f680','0x012B5D40'),('CSalMixerLimiterSSE2','00c3f7b0','00c3f7d0','00c3f7f0','0x012B5DE0')):
    thin(k,'??0%s@@QAE@XZ'%c,'%s::%s() -- the implicit constructor, written by CSalPlatform::CreateSw 0x00C3F9D0, which expands it'%(c,c),'00c3f9d0',CG)
    thin(g,'??_G%s@@UAEPAXI@Z'%c,'%s deleting destructor (slot 0 of %s), written by the file of CSalPlatform::CreateSw 0x00C3F9D0'%(c,t),'00c3f9d0',CG)
    thin(d,'??1%s@@UAE@XZ'%c,'%s::~%s() -- the implicit destructor (a jump to the base destructor 0x00C3F030), written by the file of CSalPlatform::CreateSw 0x00C3F9D0'%(c,c),'00c3f9d0',CG)
for a,t in R.items(): open(T+'/src/%s.cpp'%a,'w').write(t)
t=open(L+'/v12/sal/src/00c3f9d0.cpp').read()
if 'CSALMIXER_CHANNEL_FRAME' not in t: t=t.replace('#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23\n','#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23\n#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME\n',1)
open(T+'/src/00c3f9d0.cpp','w').write(t); R['00c3f9d0']=t
open(T+'/all.lst','w').write('\n'.join(sorted(R))+'\n'); print(len(R))
