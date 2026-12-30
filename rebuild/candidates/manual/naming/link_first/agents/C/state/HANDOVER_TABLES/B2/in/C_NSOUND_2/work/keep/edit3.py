# edit3.py: after the check of 29 December. Shared classes for the rows of the instances, typed parameters, the thread's home, slot 0 of the buffered reader, comments
import glob,os,shutil,re
B='SCRATCH/lanes/CD2/n2/st/rebuild/src/compiled/00/'; TR='SCRATCH/lanes/CD2/tree/rebuild/src/compiled/00/'
def P(r): f=glob.glob(B+'c?/*_%s.cpp'%r); assert len(f)==1,(r,f); return f[0]
def R(r): return open(P(r),newline='',errors='surrogateescape').read().replace('\r\n','\n')
def W(r,t): open(P(r),'w',newline='',errors='surrogateescape').write(t if t.endswith('\n') else t+'\n')
def rep(r,*E):
    t=R(r)
    for a,b in E: assert t.count(a)==1,(r,a[:90],t.count(a)); t=t.replace(a,b)
    W(r,t)
def cut(r,a,b,new):   # from a up to (not with) b; b None = to the end
    t=R(r); assert t.count(a)==1,(r,a[:60],t.count(a)); i=t.index(a); W(r,t[:i]+new+(t[t.index(b,i):] if b else ''))
def join(r): f=glob.glob(TR+'c?/*_%s.cpp'%r); assert len(f)==1; d=B+f[0].split('/00/')[1]; os.makedirs(os.path.dirname(d),exist_ok=True); shutil.copy(f[0],d)
for r in ('00c354a0','00c2d490','00c2d2f0','00c16050','00c4b300','00c4b270','00c25c20','00c38870','00c38880','00c38a40','00c38ac0','00c39130'): join(r)
PB='#define FABLE_RETAIL_CINSTANCE_PLAYBACK\n'; IH='#include "libpk/CInstance.h"\n\n'; MH='#define FABLE_RETAIL_CINSTANCEMANAGER_INSTANCES\n'; MI='#include "libpk/CInstanceManager.h"\n\n'
# --- the instance
cut('00c38830','class CInstance { public:','bool CInstance::IsFinished',PB+IH)
cut('00c38840','class CInstance { public:','bool CInstance::IsIdle',PB+IH)
rep('00c38890',('#define FABLE_RETAIL_CINSTANCE_GETPOSITION\n',PB),('GetPosition@','GetLength@'),('CInstance::GetPosition() const -- the word at +0x170: the position of the last start message.','CInstance::GetLength() const -- the word at +0x170: the length of the stream in frames.'),('long CInstance::GetPosition()','long CInstance::GetLength()'),('return m_position;','return m_length;'),
 ('// Name: descriptive (libpk has no PDB or RTTI; GameCODA 2.10 SDK searched: no name), after the member that it returns. The only caller is\n//   CInstanceManager::GetCurrentInfo 0x00C2D420.','// Name: descriptive (libpk has no PDB or RTTI; GameCODA 2.10 SDK searched: no name). The word is the last one of the answer to the open request (0x00C38A97), which Run 0x00C47F10\n//   fills from slot 1 of the decoder, IAudioStream::GetLength. CSoundPlayer::GetEngineStatus 0x00C15D50 divides the position by it. Caller: CInstanceManager::GetCurrentInfo 0x00C2D420.'))
def getter(r,n,m,off,say): W(r,'''// CInstance::%s() const -- the word at +0x%s: %s
// Leaf: ?%s@CInstance@@QBEJXZ
%s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 7 bytes.
'''%(n,off,say[0],n,say[1],r.upper())+PB+IH+'''long CInstance::%s() const
{
    return %s;
}
'''%(n,m))
getter('00c38880','GetPosition','m_position','174',('the position in the stream, in frames.','// Name: descriptive (libpk has no PDB or RTTI; GameCODA 2.10 SDK searched: no name). The word comes with every answer to a seek or a read request (0x00C38A85, 0x00C38ADF); Run\n//   0x00C47F10 fills it from the position of the stream, 0x00C62780. CSoundPlayer::GetEngineStatus 0x00C15D50 divides it by the length and gives the quotient out as `position`,\n//   the name of LHA::CMusicSystem::GetEngineStatus in FableWin.pdb and Ego_r.pdb. Caller: CInstanceManager::GetCurrentInfo 0x00C2D420.'))
getter('00c38870','GetLoopCount','m_loopCount','178',('the loops that are left, -1 for no end.','// Name: descriptive (libpk has no PDB or RTTI; GameCODA 2.10 SDK searched: no name). The word comes with every answer to a seek or a read request (0x00C38A91, 0x00C38AE5); Run\n//   0x00C47F10 fills it from the stream, 0x00C628C0. It starts as LoopCount of LHA::CMusicPlayOptions (FableWin.pdb, Ego_r.pdb), which UseInstance 0x00C2D260 passes on, and\n//   CPKDecompressedStream::Read 0x00C62790 counts it down at each rewind. Caller: CInstanceManager::GetCurrentInfo 0x00C2D420.'))
rep('00c38a40',('format, position; +0x40: valid flag, two words)','format, length; +0x40: valid flag, position, loop count)'),("the first's position at +0x170","the first's length at +0x170"),('    long m_position;                                    // +0xc','    long m_length;                                      // +0xc'),
 ('    long m_param1;                                      // +4\n    long m_param2;                                      // +8','    long m_position;                                    // +4\n    long m_loopCount;                                   // +8'),('    m_param1 = format.m_param1;\n    m_param2 = format.m_param2;\n    m_position = stream.m_position;','    m_position = format.m_position;\n    m_loopCount = format.m_loopCount;\n    m_length = stream.m_length;'))
rep('00c38ac0',('keep its two parameter words at +0x174 / +0x178','keep its position and loop count at +0x174 / +0x178'),('    long m_param1;                             // +4\n    long m_param2;                             // +8','    long m_position;                           // +4\n    long m_loopCount;                          // +8'),('    m_param1 = message.m_param1;\n    m_param2 = message.m_param2;','    m_position = message.m_position;\n    m_loopCount = message.m_loopCount;'))
rep('00c39130',('    m_position = -1;\n    m_param1 = -1;\n    m_param2 = -1;','    m_length = -1;\n    m_position = -1;\n    m_loopCount = -1;'))
rep('00c38d60',('            m_param1 = -1;\n            m_param2 = -1;\n            m_position = -1;','            m_position = -1;\n            m_loopCount = -1;\n            m_length = -1;'))
cut('00c38a20','#include "libpk/CASyncDecoder.h"','void CInstance::Start()',PB+IH)
rep('00c38a20',('m_decoder.RequestExit(reinterpret_cast<CDecoderExitReplyMailbox*>(m_exitReply));','m_registry.RequestExit(reinterpret_cast<CDecoderExitReplyMailbox*>(&m_entry));'))
t=R('00c38cd0'); i=t.index('#include "libpk/CASyncDecoder.h"'); W('00c38cd0','''// CInstance::Setup(files, name, mode, amount, loopCount, segment, gain, time) -- starts a file on this instance: the volume at 0, then on its way to `gain` within `time`; the open and
//   the seek request to the decoder; length, loop count and position at -1; state 1
// Leaf: ?Setup@CInstance@@QAEXPAVPKCFileManager@@PBGJMJABUPKCBufferedReaderParams@@MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38CD0, 135 bytes (+ int3 padding), thiscall, `ret 20h` (eight dword arguments).
// Name: descriptive (libpk has no PDB or RTTI). The class is CInstance: the only caller, CInstanceManager::UseInstance 0x00C2D260, calls it at 0x00C2D299 on m_instances[index]
//   and passes the manager's file manager, the text of the request's name, SeekType, SeekOffset and LoopCount, the manager's reader parameters, BalanceGain and FadeIn.
// Parameter types: file manager, wide text and reader parameters go on to RequestOpen 0x00C484B0; `mode`, `amount` and `loopCount` to RequestSeek 0x00C48300; `gain` and `time` to
//   CInterpolatedFloat::SetTarget 0x00C3A950, which takes floats. The names of the first and the last two are those of the members they come from.
// Shape: the two SetTarget calls share `lea edi`; edi then holds the decoder for both requests; the -1 chain stores the rightmost target first (+0x174, +0x178, +0x170).
'''+PB+IH+'''void CInstance::Setup(PKCFileManager* files, const unsigned short* name, long mode, float amount, long loopCount, const PKCBufferedReaderParams& segment, float gain, float time)
{
    m_138.SetTarget(0.0f, 0.0f);
    m_138.SetTarget(gain, time);
    m_registry.RequestOpen(files, name, segment, reinterpret_cast<CDecoderOpenReplyMailbox*>(&m_94.m_entry));
    m_registry.RequestSeek(mode, amount, loopCount, reinterpret_cast<CDecoderSeekReplyMailbox*>(&m_2c.m_entry));
    m_length = m_loopCount = m_position = -1;
    m_state = 1;
}
''')
rep('00c38d60',('!(unsigned char)m_138.IsSettledAtZero()','!m_138.IsSettledAtZero()'),
 ('The only caller 0x00C2D490 binds\n//   ?Update@CInstance@@QAEXJJJ@Z; the counts are unsigned','The only caller is\n//   CInstanceManager::Update 0x00C2D490; the counts are unsigned'),
 ("frames / samples go to the ctor's unsigned slots: NAME_FIXES)","frames / samples go to the ctor's unsigned parameters)"))
cut('00c3a8f0','struct CInterpolatedFloat {',None,'#define FABLE_RETAIL_CINTERPOLATEDFLOAT_RAMP\n'+IH+'''bool CInterpolatedFloat::IsSettledAtZero() const
{
    return m_time == m_duration && GetValue() == 0.0f;
}
''')
rep('00c3a8f0',('?IsSettledAtZero@CInterpolatedFloat@@QBEJXZ','?IsSettledAtZero@CInterpolatedFloat@@QBE_NXZ'),('equals 0.0f): 1 if so, else 0','equals 0.0f)'),('plain `ret`, long result.','plain `ret`, bool result: its only caller tests al (0x00C38FC8).'),
 ('''`m_time != m_duration` loads the right operand first (`fld [+18h] ; fld [+14h] ; fucompp`); the inline GetValue
//   wraps in register form and joins; `value == 0.0f` loads the constant then `fxch`; `if (== ) return 1; return 0;` keeps the 1 exit on the
//   fall-through and shares the trailing zero exit with the first test.''','''`m_time == m_duration` loads the right operand first (`fld [+18h] ; fld [+14h] ; fucompp`); the inline GetValue
//   wraps in register form and joins; `GetValue() == 0.0f` loads the constant then `fxch`; both tests share the zero exit.'''))
# --- the manager
cut('00c2d260','class CInstanceManager;\n',None,MH+PB+'#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS\n'+MI+'''void CInstanceManager::UseInstance(unsigned int index, const SThemeRequest* request)
{
    m_instances[index].Setup(m_pFiles, request->FileName, request->SeekType, request->SeekOffset, request->LoopCount, m_segment, request->BalanceGain, request->FadeIn);
}
''')
rep('00c2d260',("UseInstance(unsigned int index, SThemeRequest* request) -- start the request on instance[index]: hand the instance the manager's +0x31C word, the request's name string, its three play words, the manager and the request's range words",
 "UseInstance(unsigned int index, const SThemeRequest* request) -- start the request on instance[index]: hand the instance the file manager, the request's file name, seek type, seek offset and loop count, the reader parameters at the start of the manager, the balance gain and the fade-in time"),
 ('?UseInstance@CInstanceManager@@QAEXIPAUSThemeRequest@@@Z','?UseInstance@CInstanceManager@@QAEXIPBUSThemeRequest@@@Z'),('0x00C2D490 (binds this spelling) and','0x00C2D490 and'))
cut('00c2d260','// Layout: the landed Update model','// Shape:','// Layout: libpk/CInstanceManager.h. The function only reads the request.\n')
cut('00c2d420','#include "libpk/CFader.h"','// Same-TU body',MH+PB+MI)
cut('00c2d420','int CInstanceManager::GetCurrentInfo(long* a',None,'''int CInstanceManager::GetCurrentInfo(long* position, long* loopCount, long* length)
{
    CInstance* instance = GetCurrentInstance();
    if (!instance) {
        *length = -1;
        *position = -1;
        *loopCount = 0;
        if (!m_bPending)
            return 0;
    } else {
        *position = instance->GetPosition();
        *length = instance->GetLength();
        *loopCount = instance->GetLoopCount();
    }
    return 1;
}
''')
rep('00c2d420',('GetCurrentInfo(long* a, long* b, long* c) -- ','GetCurrentInfo(long* position, long* loopCount, long* length) -- '),('(+0x174 to *a, +0x178 to *b, +0x170 to *c)','(the position +0x174, the loop count +0x178, the length +0x170)'),('CInstance::GetInfo174 @ 0x00C38880, GetPosition @ 0x00C38890,','CInstance::GetPosition @ 0x00C38880, GetLength @ 0x00C38890,'),('GetInfo178 @ 0x00C38870','GetLoopCount @ 0x00C38870'),
 ('landed as "CNavSwitchableLeafNode::GetRegion":\n//   null','landed separately:\n//   null'))
cut('00c2d520','#define FABLE_RETAIL_CRAMPEDPARAM_GETVALUE_WRAPPED\n','\nCInstance* CInstanceManager::FindQuietestInstance',MH+PB+'#define FABLE_RETAIL_CINTERPOLATEDFLOAT_RAMP\n'+MI[:-1])
rep('00c2d520',('instance->m_volume.GetValue() < best->m_volume.GetValue()','instance->m_138.GetValue() < best->m_138.GetValue()'))
cut('00c2d5e0','#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME\n','void CInstanceManager::Assign',MH+PB+MI)
rep('00c2d5e0',('UseInstance(index, const_cast<SThemeRequest*>(request));','UseInstance(index, request);'),('instance->m_volume.SetTarget(0, 0);','instance->m_138.SetTarget(0, 0);'))
cut('00c2d490','class CRampedParam {','void CInstanceManager::Update()',MH+PB+MI)
rep('00c2d490',('instance.Update(m_updateA, m_updateB, m_updateC);\n            if','instance.Update(m_frames, m_frameSamples, m_primeFrames);\n            if'),('instance.Update(m_updateA, m_updateB, m_updateC);\n                m_bP','instance.Update(m_frames, m_frameSamples, m_primeFrames);\n                m_bP'),
 ('// Leaf: Update\n','// Leaf: ?Update@CInstanceManager@@QAEXXZ\n'),('with the three update words (+0x0C/+0x10/+0x14)','with the frame count, the samples of a frame and the frames to prime (+0x0C/+0x10/+0x14)'),(' (same TU; the landed Assign\'s "Use")',' (same TU)'))
rep('00c2d2f0',('// Leaf: ??0CInstanceManager@@QAE@PAVPKCFileManager@@ABUSBufferedReaderSegment@@KKKM@Z','// Leaf: ??0CInstanceManager@@QAE@PAVPKCFileManager@@ABUPKCBufferedReaderParams@@KKKM@Z'),('const SBufferedReaderSegment& segment','const PKCBufferedReaderParams& segment'))
rep('00c16050',('''    SBufferedReaderSegment segment;                // the two disk buffer counts are swapped on the way in
    segment.m_0 = options.DiskByteGranularity;
    segment.m_4 = options.DiskBackBufferCount;
    segment.m_8 = options.DiskFrontBufferCount;
''','''    PKCBufferedReaderParams segment;               // the two disk buffer counts are swapped on the way in
    segment.Granularity = options.DiskByteGranularity;
    segment.ExtraBuffers = options.DiskBackBufferCount;
    segment.BaseBuffers = options.DiskFrontBufferCount;
'''))
# --- channel and source
cut('00c38510','#define FABLE_RETAIL_CRAMPEDPARAM_GETVALUE_WRAPPED\n','float CSoundAtmosChannel::GetGain() const','#define FABLE_RETAIL_CRAMPEDPARAM_GETVALUE_WRAPPED\n#define FABLE_RETAIL_CSOUNDATMOSCHANNEL_GETGAIN\n#include "libpk/CSoundAtmos.h"\n\n')
cut('00c46f40','struct CScaleOwner {',None,'''#define FABLE_RETAIL_CSOUNDATMOSCHANNEL_GETGAIN
#define FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
#define FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME
#include "libpk/CSoundEmitter.h"

float CAmbientSource::GetVolume()
{
    return static_cast<CSoundAtmosChannel*>(m_pDefinition)->GetGain() * m_pOwner->m_gain;
}
''')
cut('00c46f40','// The manifest label for this body','//\n// Retail bytes',"// The manifest label for this body is propagated and is not trusted. The definition is a channel: GetGain 0x00C38510 reads the ramp at +0x0C of it, where the\n//   constructor 0x00C38570 of CSoundAtmosChannel sets one up. The factor is the emitter's m_gain at +0x10 (libpk/CSoundEmitter.h).\n")
rep('00c46f40',('times the scale at +0x10 of the owner at +0x00','times the gain at +0x10 of the emitter at +0x00'))
cut('00c44a90','struct CSoundAtmosChannel { float GetGain() const; };','class CAmbientEmitter { public:','')
rep('00c44a90',('class CAmbientEmitterOwner {','#define FABLE_RETAIL_CSOUNDATMOSCHANNEL_GETGAIN\n#include "libpk/CSoundAtmos.h"                      // CSoundAtmosChannel\n\nclass CAmbientEmitterOwner {'))
# --- the string
t=R('00c168b0'); W('00c168b0','''// PKCWideString::PKCWideString(const unsigned short* text) -- both words of the array zero, then the text assigned (Assign 0x00C16820)
// Leaf: ??0PKCWideString@@QAE@PBG@Z
// Flags: /O2 /Oy /W3 /EHsc
// Name: descriptive (libpk has no PDB or RTTI). The constructor of 0x00C16900 from a text: the same zeroed array, the same Assign, and the destructor 0x00C169A0 of the array in
//   its clean-up code. No direct call in Fable.exe leads here; the manifest label is propagated.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C168B0, 70 bytes (+ int3 padding). Built under /EHsc.
'''+re.search(r'(?m)^// Retail bytes:.*\n',t)[0].replace('push offset __ehhandler ;','push offset __ehhandler ;').replace('mov eax,[thing]','mov eax,[text]').replace('call Set','call Assign')+'''// Shape: the array constructor is expanded, its destructor is out of line, so EH state 0 begins with the array; the zero is shared with the state store.
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_CTOR
#include "libpk/PKCWideString.h"

PKCWideString::PKCWideString(const unsigned short* text)
{
    Assign(text);
}
''')
# --- the open arguments: both members written by the compiler
rep('00c48e00',('#define FABLE_RETAIL_SOPENARGS_CTOR_DECL\n',''),('constructor 228: both times the compiler calls a copy constructor of the message, which Fable.exe does not have.',"constructor 228: both times the compiler calls a copy constructor of the message, which Fable.exe does not have.\n// Inline-budget: FABLE_RETAIL_SOPENARGS_COPY_DECL -- in this row alone the class text of SOpenArgs declares its default and its copy constructor, without a body; all other\n//   rows leave both to the compiler, and Fable.exe's copy constructor 0x00C48770 is the compiler's own. Fable.exe calls it here; without the declarations VC7.1 expands it (322 bytes)."))
rep('00c48770',('length 57 bytes','length 59 bytes'),('four words copied, the name by PKCWideString\'s copy constructor 0x00C16900.','''four words copied, the name by PKCWideString's copy constructor 0x00C16900 (call at 0x00C48799).
//   A copy constructor and not operator=: 0x00C16900 writes 0 to both words of its object before it reads anything, under an exception frame, so its object is raw storage; the
//   assignment of the name is 0x00C16950, which SDecoderMessage::operator= 0x00C49100 calls. The only call, 0x00C48ED2 in Pop, passes the hidden return slot + 4.'''))
# --- the thread
t=R('00c354a0'); t=re.sub(r'(?m)^(// Vendor naming wave V1.*)$','\\1\n// The class is PKCThreadManager: CASyncDecoder keeps the object at +0x38 that the constructor 0x00C355E0 builds, whose trace names .\\\\PKCThreadManager.cpp, and destroys it here. Descriptive (no PDB or RTTI).',t,count=1)
assert 'PKCThreadManager.cpp' in t; W('00c354a0',t)
rep('00c354a0',('// CInputObject_00c48290::~CInputObject_00c48290() -- EH-framed destructor: the member at +8 cleared out of line (@ 0x00C2A090), an import called with 0x14, the handle at +4 released through an import and nulled, then the member at +8 destroyed (@ 0x00C29FB0)\n',
 '// PKCThreadManager::~PKCThreadManager() -- waits for the semaphore at +8 (PKCSemaphore::Wait 0x00C2A090), sleeps 20 ms, closes the thread handle at +4 and clears it; then the semaphore is destroyed (0x00C29FB0)\n// Leaf: ??1PKCThreadManager@@QAE@XZ\n'),
 ('struct CInputObject_00c48290 {\n    unsigned char _pad[4];\n    void* m_handle;                        // +4\n    PKCSemaphore m_member;             // +8\n    ~CInputObject_00c48290();\n};\n\nCInputObject_00c48290::~CInputObject_00c48290()\n{\n    m_member.Wait();',
  'struct PKCThreadManager {                  // 12 bytes, the object of the constructor 0x00C355E0\n    void* m_pOwner;                        // +0\n    void* m_hThread;                       // +4\n    PKCSemaphore m_event;                  // +8\n    ~PKCThreadManager();\n};\n\nPKCThreadManager::~PKCThreadManager()\n{\n    m_event.Wait();'),
 ('    CloseHandle(m_handle);\n    m_handle = 0;','    CloseHandle(m_hThread);\n    m_hThread = 0;'),
 ('covers the body (the member is alive). The class stores no vtable. The manifest label is\n// propagated garbage; the class is named by address.','covers the body (the member is alive). The class stores no vtable. The manifest label is propagated.'),
 ('call CMember::Clear','call PKCSemaphore::Wait'),('call ~CMember','call ~PKCSemaphore'))
rep('00c48290',('call ~CObject','call ~PKCThreadManager'),('call ~CBase','call ~CASyncDecoderWorker'),('the owned object at +0x38','the thread object at +0x38'))
every=lambda s: s.replace('CInputObject_00c48290','PKCThreadManager')
t=R('00c25c20'); L=t.split('\n'); L=[x if x.startswith('// Vendor naming V2') else every(x) for x in L]; t='\n'.join(L); W('00c25c20',t)
rep('00c25c20',('(the landed CScriptModule_00c354a0, non-virtual)','(PKCThreadManager, not virtual)'),(' (its +0 PKCTimerManager, +0x14 module)',' (its +0 PKCTimerManager, +0x14 thread)'),
 ('PKCThreadManager* m_pModule;             // +0x14','PKCThreadManager*       m_pThread;             // +0x14'),('PKCThreadManager* module = m_pModule;','PKCThreadManager* thread = m_pThread;'),('    if (module) {\n        module->~PKCThreadManager();\n        operator delete(module);','    if (thread) {\n        thread->~PKCThreadManager();\n        operator delete(thread);'),('    m_pModule = 0;','    m_pThread = 0;'),
 ('module; the class is named by address','module).') if 'module; the class is named by address' in t else ('(0x00C2xxxx module); the class is named by address.','(0x00C2xxxx module).'))
# --- slot 0 of the buffered reader
for r in ('00c4b300','00c4b270'):
    t=R(r); n=re.sub(r'virtual void v00\(\); +// slot 0: 0x00C4AB90','virtual void OnReadComplete(bool success, unsigned char* pRequestId);   // slot 0: 0x00C4AB90',t); assert n!=t; W(r,n)
# --- comments
for r in ('00c48300','00c483a0','00c48430','00c484b0','00c48560'): rep(r,('CASyncDecoder::Run 0x00C47F10','CASyncDecoderWorker::Run 0x00C47F10'))
rep('00c47f10',(' Was IStreamOpener_00c62920 / const char* / PKCBufferedReaderParams.',' Was IStreamOpener_00c62920 / const char* / SStreamSegment.'))
# --- lengths in the head comments, measured (function without the padding behind it)
for r,a,b in (('00c16900','oracle length 80 bytes','length 77 bytes'),('00c3a8f0','89 bytes','90 bytes'),('00c44a90','25 bytes','21 bytes'),('00c483a0','oracle length 131 bytes','length 133 bytes'),('00c484b0','oracle length 170 bytes','length 171 bytes')): rep(r,(a,b))
print('ok 3b')
