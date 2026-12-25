import os,re,glob
L=os.environ['L']; T=L+'/v12/sal'; H=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/src/compiled/'
BAD=re.compile(r'CVtable_012b|CAudioWaveOut|CWaveOutDevice|@T@@|CCreatureAction|COpenALVoice|CActionParam|CActionBase|CLockedHandler|CDSoundStreamBuffer|CreateAndPlay|QueueChunk|UnqueueBuffer|LockChunk|IsChunkReady|ReturnConstant|GetMemberAddress|generated link-only|insufficient naming|<stem>|pre-existing stand-in|ScalarDeletingDestructor|DestructorShape|T::|Leaf:|C00c5|CGroupB|CAnimationOwner|C3DAnimationUtil|CNavigationLayer|CClass_|template 00412b00|manifest label|chunk label|class token|_CriticalSectionObject|CCriticalSectionObject|CodaMemory.h|IsBelow|FABLE_FORCEINLINE|by address')
P='#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23\n'
IN='#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS\n#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR\n'
DO='#define FABLE_RETAIL_CSALOUTPUTKS_OUTPUT_DTOR_DECL_ONLY   // the deleting destructor of the base that this object writes is then retail\'s form (0x00C572D0)\n'
AL='#include "engine/CSalOutputOpenAL.h"\n'; MM='#include "rebuild_abi.h"\n#include "engine/CSalOutputMM.h"\n'; NU='#include "rebuild_abi.h"\n#include "engine/CSalOutputNull.h"\n'
SDK='one source, the GameCODA SDK 2.10 (CODAApi.lib, %s): the class whose table %s holds this function in slot %s.'
R={}
def g(a,leaf,first,name,body,flags=None): R[a]=(leaf,first,name,body,flags)
OA='descriptive: neither the SDK nor a PDB has the class (engine/CSalOutputOpenAL.h); the method name is that of slot %s of CSalOutput.'
def old(a):
    f=glob.glob(H+'%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)); assert len(f)==1; return f[0],open(f[0],encoding='latin1',newline='').read().replace('\r\n','\n')
def code(a,defs=True):
    t=old(a)[1].split('\n'); i=next(k for k,l in enumerate(t) if l and not l.startswith('//')); return '\n'.join(t[i:])
def fn(a,start):   # the function text of HEAD from its signature on
    c=code(a); i=c.index(start); return c[i:].rstrip('\n')+'\n'
def api(a): return ''.join(l+'\n' for l in code(a).split('\n') if l.startswith('#define FABLE'))
m='CSalOutputOpenAL'
g('00c57780','??0%s@@QAE@XZ'%m,'CSalOutputOpenAL::CSalOutputOpenAL() -- no source, no buffers','descriptive (engine/CSalOutputOpenAL.h); the constructor stores the class table 0x012B8ED4.',P+IN+DO+AL+'''
CSalOutputOpenAL::CSalOutputOpenAL()
{
    m_pBuffers = 0;
    m_bufferCount = 0;
    m_sourceCreated = false;
    m_buffersCreated = false;
}
''')
g('00c577b0','??1%s@@UAE@XZ'%m,'CSalOutputOpenAL::~CSalOutputOpenAL() -- EH-framed: the class table 0x012B8ED4, ReleaseBuffer through its slot 5, then the inline base destructors (0x012B5868)','descriptive (engine/CSalOutputOpenAL.h); the destructor stores the class table 0x012B8ED4.',P+IN+AL+'''
CSalOutputOpenAL::~CSalOutputOpenAL()
{
    static_cast<CSalOutput*>(this)->ReleaseBuffer();   // through the table, as in CSalOutputKS (0x00C5ECA0)
}
''')
g('00c57d60','??_G%s@@UAEPAXI@Z'%m,'CSalOutputOpenAL deleting destructor (slot 0 of 0x012B8ED4)','compiler-generated; the class as in the constructor\'s file.','#include "@00c57780@"\n')
g('00c57460','?Create@%s@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z'%m,'CSalOutputOpenAL::Create(device, window, multithreaded) -- slot 1: loads the OpenAL library when it is not loaded yet; true when it is there',OA%1,'''#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#include "engine/CSalOpenAL.h"
'''+P+AL+'''
bool CSalOutputOpenAL::Create(const GUID* device, HWND window, bool multithreaded)
{
    if (!g_OpenAL.IsLoaded())
        g_OpenAL.LoadDLL(false);
    return g_OpenAL.IsLoaded();
}
''')
g('00c57490','?Release@%s@@UAEXXZ'%m,'CSalOutputOpenAL::Release() -- slot 2: releases the source and the buffers through slot 5',OA%2,P+AL+'''
void CSalOutputOpenAL::Release()
{
    ReleaseBuffer();
}
''')
b=fn('00c57800','{\n    switch').replace('channels','nChannels').replace('m_blockBytes','m_frameBytes').replace('m_hasSource','m_sourceCreated').replace('m_created','m_buffersCreated').replace('bytes >> 7','nSamples >> 7').replace('m_620','m_writeIndex').replace('m_624','m_readIndex').replace('(unsigned int*)CodaMalloc(m_bufferCount * 4)','(unsigned int*)CodaMalloc(m_bufferCount * sizeof(unsigned int))')
g('00c57800','?CreateBuffer@%s@@UAE_NII@Z'%m,'CSalOutputOpenAL::CreateBuffer(nChannels, nSamples) -- slot 3: the 16-bit OpenAL format for the channel count, one source and a ring of nSamples / 128 buffers',OA%3,api('00c57800')+'#include "engine/CSalOpenALVoice.h"\n#include "engine/CodaMemory.h"\n'+P+AL+'\nbool CSalOutputOpenAL::CreateBuffer(unsigned int nChannels, unsigned int nSamples)\n'+b)
g('00c579c0','?ReleaseBuffer@%s@@UAEXXZ'%m,'CSalOutputOpenAL::ReleaseBuffer() -- slot 5: stops and deletes the source, deletes the buffers, frees their names',OA%5,api('00c579c0')+'#include "engine/CSalOpenALVoice.h"\n'+P+AL+'\nvoid CSalOutputOpenAL::ReleaseBuffer()\n'+fn('00c579c0','{\n    if (m_sourceCreated)'))
g('00c57af0','?FrameIsReady@%s@@UAE_NXZ'%m,'CSalOutputOpenAL::FrameIsReady() -- slot 6: true while not every buffer is queued, else when the source has finished one (AL_BUFFERS_PROCESSED)',OA%6,api('00c57af0')+'#include "engine/CSalOpenALVoice.h"\n'+P+AL+'\nbool CSalOutputOpenAL::FrameIsReady()\n'+fn('00c57af0','{\n    if (m_queuedCount'))
g('00c574a0','?FrameLock@%s@@UAEPAXXZ'%m,'CSalOutputOpenAL::FrameLock() -- slot 7: the frame to fill is the object\'s own',OA%7,P+AL+'''
void* CSalOutputOpenAL::FrameLock()
{
    return m_frame;
}
''')
g('00c57d80','?FrameUnlock@%s@@UAEXPAX@Z'%m,'CSalOutputOpenAL::FrameUnlock(frame) -- slot 8: takes the finished buffers off the source, queues the new frame, starts the source again when it stands',OA%8,api('00c57d80')+'#include "engine/CSalOpenALVoice.h"\n'+P+AL+'\nvoid CSalOutputOpenAL::FrameUnlock(void*)\n'+fn('00c57d80','{\n    int processed').replace('((COpenALVoice*)this)->UnqueueBuffer()','UnqueueFrame()').replace('QueueChunk','QueueFrame'))
g('00c57400','?GetMinBufferSamples@%s@@UBEIXZ'%m,'CSalOutputOpenAL::GetMinBufferSamples() -- slot 9: 0x1180 samples, as CSalOutputDs',OA%9,P+AL+'''
unsigned int CSalOutputOpenAL::GetMinBufferSamples() const
{
    return 0x1180;
}
''')
g('00c57b60','?QueueFrame@%s@@IAEXXZ'%m,'CSalOutputOpenAL::QueueFrame() -- fills the next buffer of the ring with the frame (44100 Hz) and queues it on the source','descriptive, by what it does; called by FrameUnlock 0x00C57D80 only.',api('00c57b60')+'#include "engine/CSalOpenALVoice.h"\n'+P+AL+'\nvoid CSalOutputOpenAL::QueueFrame()\n'+fn('00c57b60','{\n    g_OpenAL').replace('m_chunkSize','m_frameBytes').replace('m_chunk','m_frame'))
g('00c57c90','?UnqueueFrame@%s@@IAEXXZ'%m,'CSalOutputOpenAL::UnqueueFrame() -- takes the oldest finished buffer of the ring off the source','descriptive, by what it does; called by FrameUnlock 0x00C57D80 only.',api('00c57c90')+'#include "engine/CSalOpenALVoice.h"\n'+P+AL+'\nvoid CSalOutputOpenAL::UnqueueFrame()\n'+fn('00c57c90','{\n    g_OpenAL').replace('m_numBuffers','m_bufferCount').replace('m_queued;','m_queuedCount;'))
r='CSalOutputOpenALReverb'
g('00c573e0','??0%s@@QAE@XZ'%r,'CSalOutputOpenALReverb::CSalOutputOpenALReverb() -- the base constructor 0x00C57780, then the class table 0x012B8E20','descriptive (engine/CSalOutputOpenAL.h); the constructor stores the class table 0x012B8E20.',P+IN+AL+'''
CSalOutputOpenALReverb::CSalOutputOpenALReverb()
{
}
''')
g('00c57410','??1%s@@UAE@XZ'%r,'CSalOutputOpenALReverb::~CSalOutputOpenALReverb() -- the class table 0x012B8E20, then the base destructor 0x00C577B0 (tail jump)','descriptive (engine/CSalOutputOpenAL.h); the destructor stores the class table 0x012B8E20.',P+AL+'''
CSalOutputOpenALReverb::~CSalOutputOpenALReverb()
{
}
''')
g('00c57440','??_G%s@@UAEPAXI@Z'%r,'CSalOutputOpenALReverb deleting destructor (slot 0 of 0x012B8E20)','compiler-generated; the class as in the constructor\'s file.','#include "@00c573e0@"\n')
g('00c57420','?CreateReverbBuffer@%s@@UAE_NI@Z'%r,'CSalOutputOpenALReverb::CreateReverbBuffer(nSamples) -- slot 4 of 0x012B8E20: one channel through CreateBuffer (0x00C57800)','descriptive; the slot has this name in CSalOutput and CSalOutputDsReverb (engine/CSalOutputKS.h, engine/CSalOutputDs.h).',P+AL+'''
bool CSalOutputOpenALReverb::CreateReverbBuffer(unsigned int nSamples)
{
    if (!CreateBuffer(1, nSamples))
        return false;
    return true;
}
''')
n='CSalOutputNull'; t9='0x012B9174'; O='SalOutputNull.obj'
g('00c5eec0','??0%s@@QAE@XZ'%n,'CSalOutputNull::CSalOutputNull() -- the class table 0x012B9174, no frames ready','one source, the GameCODA SDK 2.10 (CODAApi.lib, %s); CSalPlatform::CreateSw 0x00C3F9D0 builds the class with it.'%O,P+IN+DO+NU+'''
CSalOutputNull::CSalOutputNull()
{
    m_readyCount = 0;
}
''')
g('00c5eef0','??1%s@@UAE@XZ'%n,'CSalOutputNull::~CSalOutputNull() -- EH-framed: the class table 0x012B9174, ReleaseBuffer through its slot 5, then the inline base destructors (0x012B5868)','one source, the GameCODA SDK 2.10 (CODAApi.lib, %s); the destructor stores the class table 0x012B9174.'%O,P+IN+NU+'''
CSalOutputNull::~CSalOutputNull()
{
    static_cast<CSalOutput*>(this)->ReleaseBuffer();   // through the table, as in CSalOutputKS (0x00C5ECA0)
}
''')
g('00c5ef40','??_G%s@@UAEPAXI@Z'%n,'CSalOutputNull deleting destructor (slot 0 of 0x012B9174)','compiler-generated; the class as in the constructor\'s file.','#include "@00c5eec0@"\n')
g('00c5ee10','?Create@%s@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z'%n,'CSalOutputNull::Create(device, window, multithreaded) -- slot 1: nothing to open',SDK%(O,t9,1),P+NU+'''
bool CSalOutputNull::Create(const GUID*, HWND, bool)
{
    return true;
}
''')
g('00c5ee50','?ReleaseBuffer@%s@@UAEXXZ'%n,'CSalOutputNull::ReleaseBuffer() -- slot 5: no frames ready',SDK%(O,t9,5),P+NU+'''
void CSalOutputNull::ReleaseBuffer()
{
    m_readyCount = 0;
}
''')
g('00c5eea0','?FrameLock@%s@@UAEPAXXZ'%n,'CSalOutputNull::FrameLock() -- slot 7: the frame to fill is the object\'s own',SDK%(O,t9,7),P+NU+'''
void* CSalOutputNull::FrameLock()
{
    return m_frameBuffer;
}
''')
g('00c5eee0','?GetMinBufferSamples@%s@@UBEIXZ'%n,'CSalOutputNull::GetMinBufferSamples() -- slot 9: 128 samples',SDK%(O,t9,9),P+NU+'''
unsigned int CSalOutputNull::GetMinBufferSamples() const
{
    return 128;
}
''')
k='CSalOutputMM'; t9='0x012B8FCC'; O='SalOutputMM.obj'; WH='#define FABLE_RETAIL_CSALOUTPUTMM_WAVEHDR\n'
g('00c5d750','??0%s@@QAE@XZ'%k,'CSalOutputMM::CSalOutputMM() -- the class table 0x012B8FCC, the mutex built in place (0x012B8FC8), no device, no buffer','one source, the GameCODA SDK 2.10 (CODAApi.lib, %s); CSalPlatform::CreateSw 0x00C3F9D0 builds the class with it.'%O,P+IN+DO+MM+'''
CSalOutputMM::CSalOutputMM()
{
    m_hWaveOut = 0;
    m_pWaveHeaderTable = 0;
    m_pBuffer = 0;
    m_nFrames = 0;
}
''')
g('00c5d790','??1%s@@UAE@XZ'%k,'CSalOutputMM::~CSalOutputMM() -- EH-framed: the class table 0x012B8FCC, ReleaseBuffer through its slot 5, the mutex, then the inline base destructors (0x012B5868)','one source, the GameCODA SDK 2.10 (CODAApi.lib, %s); the destructor stores the class table 0x012B8FCC.'%O,P+IN+MM+'''
CSalOutputMM::~CSalOutputMM()
{
    static_cast<CSalOutput*>(this)->ReleaseBuffer();   // through the table, as in CSalOutputKS (0x00C5ECA0)
}
''')
g('00c5da40','??_G%s@@UAEPAXI@Z'%k,'CSalOutputMM deleting destructor (slot 0 of 0x012B8FCC)','compiler-generated; the class as in the constructor\'s file.','#include "@00c5d750@"\n')
g('00c5d5f0','?Create@%s@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z'%k,'CSalOutputMM::Create(device, window, multithreaded) -- slot 1: true when Windows has a wave output device',SDK%(O,t9,1),'extern "C" __declspec(dllimport) unsigned int __stdcall waveOutGetNumDevs();   // IAT 0x01440498\n'+P+MM+'''
bool CSalOutputMM::Create(const GUID*, HWND, bool)
{
    if (waveOutGetNumDevs() == 0)
        return false;
    return true;
}
''')
g('00c5d600','?Release@%s@@UAEXXZ'%k,'CSalOutputMM::Release() -- slot 2: releases the device and the buffers through slot 5',SDK%(O,t9,2),P+MM+'''
void CSalOutputMM::Release()
{
    ReleaseBuffer();
}
''')
g('00c5d690','?FrameIsReady@%s@@UAE_NXZ'%k,'CSalOutputMM::FrameIsReady() -- slot 6: true while fewer frames are queued than there are',SDK%(O,t9,6),P+MM+'''
bool CSalOutputMM::FrameIsReady()
{
    return m_nFrameCount < m_nFrames;
}
''')
g('00c5d6a0','?FrameLock@%s@@UAEPAXXZ'%k,'CSalOutputMM::FrameLock() -- slot 7: the memory of the next block',SDK%(O,t9,7),P+WH+MM+'''
void* CSalOutputMM::FrameLock()
{
    return m_pWaveHeaderTable[m_nFrameIndex].lpData;
}
''')
g('00c5d780','?GetMinBufferSamples@%s@@UBEIXZ'%k,'CSalOutputMM::GetMinBufferSamples() -- slot 9: 0x1180 samples',SDK%(O,t9,9),P+MM+'''
unsigned int CSalOutputMM::GetMinBufferSamples() const
{
    return 0x1180;
}
''')
g('00c5d6b0','?FrameUnlock@%s@@UAEXPAX@Z'%k,'CSalOutputMM::FrameUnlock(frame) -- slot 8: plays the block, counts it under the mutex, goes on to the next',SDK%(O,t9,8),'extern "C" __declspec(dllimport) unsigned int __stdcall waveOutWrite(struct HWAVEOUT__*, struct wavehdr_tag*, unsigned int);   // IAT 0x01440488\n'+P+'#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE\n'+WH+MM+'''
void CSalOutputMM::FrameUnlock(void*)
{
    waveOutWrite(m_hWaveOut, &m_pWaveHeaderTable[m_nFrameIndex], sizeof(wavehdr_tag));
    m_mutexFrameCount.Enter();
    ++m_nFrameCount;
    m_mutexFrameCount.Leave();
    ++m_nFrameIndex;
    if (m_nFrameIndex == m_nFrames)
        m_nFrameIndex = 0;
}
''')
g('00c5d720','?WaveCallback@%s@@CGXPAUHWAVEOUT__@@IKKK@Z'%k,'CSalOutputMM::WaveCallback(...) -- the callback of waveOutOpen: a block is played (WOM_DONE), so one frame fewer is queued','one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputMM.obj); CreateBuffer 0x00C5D7F0 gives its address to waveOutOpen.',P+'#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE\n#define FABLE_RETAIL_CSALOUTPUTMM_WAVECALLBACK\n'+MM+'''
void __stdcall CSalOutputMM::WaveCallback(HWAVEOUT__*, unsigned int msg, unsigned long instance, unsigned long, unsigned long)
{
    if (msg == 0x3BD) {   // WOM_DONE
        CSalOutputMM* output = (CSalOutputMM*)instance;
        output->m_mutexFrameCount.Enter();
        --output->m_nFrameCount;
        output->m_mutexFrameCount.Leave();
    }
}
''')
c=fn('00c5d610','{\n    if (m_hDevice').replace('m_hDevice','m_hWaveOut').replace('m_headerCount','m_nFrames').replace('m_pHeaders','m_pWaveHeaderTable').replace('m_pSamples','m_pBuffer').replace('sizeof(WAVEHDR)','sizeof(wavehdr_tag)').replace('unsigned long i','unsigned int i')
g('00c5d610','?ReleaseBuffer@%s@@UAEXXZ'%k,'CSalOutputMM::ReleaseBuffer() -- slot 5: resets the device, gives its blocks back, closes it, frees the block headers and the samples',SDK%(O,t9,5),'''struct HWAVEOUT__;struct wavehdr_tag;
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutReset(HWAVEOUT__* device);
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutUnprepareHeader(HWAVEOUT__* device, wavehdr_tag* header, unsigned int size);
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutClose(HWAVEOUT__* device);
'''+'#include "engine/CodaMemory.h"\n'+P+WH+MM+'\nvoid CSalOutputMM::ReleaseBuffer()\n'+c)
c=code('00c5d7f0'); s0=c.index('struct WAVEFORMATEX_18'); s1=c.index('struct WAVEHDR_32'); wf=c[s0:s1]; body=c[c.index('{\n    BufferCount'):]
for x,y in (('BufferCount','m_nFrames'),('QueuedCount','m_nFrameCount'),('WriteIndex','m_nFrameIndex'),('Headers','m_pWaveHeaderTable'),('WaveOutProc','WaveCallback'),('WaveOut','m_hWaveOut'),('AudioAlloc','CodaMalloc'),('WAVEHDR_32','wavehdr_tag'),('bufferBytes','nSamples'),('Buffer','m_pBuffer'),('channels','nChannels')):
    body=re.sub(r'(?<![A-Za-z_])'+x+r'(?![A-Za-z_])',y,body)
g('00c5d7f0','?CreateBuffer@%s@@UAE_NII@Z'%k,'CSalOutputMM::CreateBuffer(nChannels, nSamples) -- slot 3: opens the wave device at 44100 Hz and queues nSamples / 128 silent blocks',SDK%(O,t9,3),'''extern "C" void* __cdecl memset(void* dest, int value, unsigned int bytes);
#pragma intrinsic(memset)
struct HWAVEOUT__;struct wavehdr_tag;
'''+wf+'''extern "C" __declspec(dllimport) unsigned int __stdcall waveOutOpen(HWAVEOUT__** device, unsigned int id, const WAVEFORMATEX_18* format, unsigned long callback, unsigned long instance, unsigned long flags);   // IAT 0x014404B8
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutPrepareHeader(HWAVEOUT__* device, wavehdr_tag* header, unsigned int size);   // IAT 0x01440484
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutWrite(HWAVEOUT__* device, wavehdr_tag* header, unsigned int size);           // IAT 0x01440488
#include "engine/CodaMemory.h"
'''+P+WH+'#define FABLE_RETAIL_CSALOUTPUTMM_WAVECALLBACK\n'+MM+'\nbool CSalOutputMM::CreateBuffer(unsigned int nChannels, unsigned int nSamples)\n'+body)
ds=code('00c3ec80')
g('00c3ee10','?CreateSwOpenAL@CSalPlatform@@AAE_NPBUCPLATFORMDESC@@@Z','CSalPlatform::CreateSwOpenAL(params) -- EH-framed: builds and opens the OpenAL output (0x628 bytes) and, with a hardware layer, the reverb output; the twin of CreateSwDirectSound 0x00C3EC80','descriptive, after CreateSwDirectSound: the SDK has no such member. CreateSw 0x00C3F9D0 calls it for output device 5.',ds.replace('CREATE_SW_PASS23\n','CREATE_SW_PASS23\n#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_OPENAL\n').replace('CSalOutputDs.h','CSalOutputOpenAL.h').replace('CSalOutputDsReverb','CSalOutputOpenALReverb').replace('new CSalOutputDs;','new CSalOutputOpenAL;').replace('CreateSwDirectSound','CreateSwOpenAL'))
def c3f9d0():   # C3F9D0EDIT
    x=old('00c3f9d0')[1]
    n=x.replace('#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23\n','#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23\n#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_OPENAL\n',1).replace('CreateSwBufferedDirectSound','CreateSwOpenAL')
    assert n.count('CREATE_SW_OPENAL')==1 and 'CreateSwOpenAL' in n; open(T+'/src/00c3f9d0.cpp','w',encoding='latin1').write(n)
if __name__=='__main__':
    c3f9d0()
    self={l.split('\t')[0]:l.split('\t')[1] for l in open(H+'../../oracles/self_symbols.tsv',encoding='latin1') if '\t' in l}
    drop=open(T+'/dropped.txt','w'); lst=[]
    for a,(leaf,first,name,body,flags) in R.items():
        p,t=old(a); com=[]
        for l in t.split('\n'):
            if l and not l.startswith('//'): break
            if l: com.append(l)
        keep=[]; 
        for l in com[1:]:
            if BAD.search(l): drop.write(a+' '+l+'\n')
            else: keep.append(l)
        fl=[l for l in keep if l.startswith('// Flags')]; ret=[l for l in keep if l.startswith('// Retail')]
        for l in keep:
            if l not in fl+ret: drop.write(a+' - '+l+'\n')
        import re as _r
        body=_r.sub(r'"@([0-9a-f]{8})@"',lambda m:'"../src/compiled/'+os.path.relpath(old(m[1])[0],H)+'"',body)
        o='// '+first+'\n// Leaf: '+leaf+'\n'+''.join(x+'\n' for x in fl+ret)+('' if ret else '// Retail: Fable.exe (TLC, VC7.1) @ 0x%s.\n'%a.upper())+'// Name: '+name+'\n// Naming (kit C_PKTABLES_4): the self was '+self.get(a,'?')+'.\n'+body
        open(T+'/src/%s.cpp'%a,'w',encoding='latin1').write(o); lst.append(a)
    lst.append('00c3f9d0')
    open(T+'/all.lst','w').write('\n'.join(sorted(lst))+'\n'); print(len(lst))
