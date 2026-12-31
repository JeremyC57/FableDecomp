"""w12/c.py : the texts of 12C written by hand, from the head into stage w/12v"""
import os,re,glob
W=os.environ['W'].rstrip('/')+'/'; ST=os.environ['N']+'/w/12v/'
def src(a): return glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
def out(a,t):
    p=src(a); crlf=b'\r\n' in open(p,'rb').read(); d=ST+p[p.index('rebuild/'):]; os.makedirs(os.path.dirname(d),exist_ok=True)
    open(d,'w',encoding='latin1',newline='').write(t.replace('\n','\r\n') if crlf else t)
def get(a): return open(src(a),encoding='latin1',newline='').read().replace('\r\n','\n')
def put(a,*subs):
    t=get(a)
    for s in subs:
        o,n=s[:2]; c=s[2] if len(s)>2 else 1
        assert t.count(o)==c,(a,o[:70],t.count(o)); t=t.replace(o,n)
    out(a,t)
H='#define FABLE_RETAIL_CRACBUFFER_BLOCKS\n#include "libpk/CRACBuffer.h"\n'
N='// Descriptive name: libpk is in no PDB, RTTI or string by this name; 0x00C3BF30 (CAudioFile::ReadRemote) calls it so.\n'
def crac(a,m,ret,body,what):
    out(a,'// CRACBuffer::%s() -- %s\n// Leaf: ?%s@CRACBuffer@@QAEKXZ\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s.\n%s%s\nunsigned long CRACBuffer::%s()\n{\n    return %s;\n}\n'%(m,what,m,a.upper(),N,H,m,body))
crac('00c4c010','GetHeadPadding','','m_headPadding','the bytes between the last alignment boundary and the start of the range')
crac('00c4c020','GetSize','','m_size','the size of the range in bytes')
crac('00c4c2c0','GetFirstBlock','','CheckAlignmentOffset(m_offset - m_headPadding)','the number of the first block that the range touches')
crac('00c4c2d0','GetBlockCount','','CheckAlignmentOffset(m_headPadding + m_tailPadding + m_size)','the number of blocks that the padded range covers')
t=get('00c4c1d0'); a=t.index('struct CBuffer_00c4c1d0 {'); b=t.index('unsigned long CBuffer_00c4c1d0::'); t=t[:a]+t[b:]
t=t.replace('CBuffer_00c4c1d0','CRACBuffer').replace('// The sibling callers at 0x00C4C2C0 / 0x00C4C2D0 pass the free and used extents. The classes are named by address.\n','// Callers: GetFirstBlock 0x00C4C2C0, GetBlockCount 0x00C4C2D0 and 0x00C3BF30.\n'+N+H); out('00c4c1d0',t)

# ---- the driver records of a bank: header switches in libpk/CBankProcessor.h
def hdr(p,*subs):
    b=open(W+'rebuild/include/'+p,encoding='latin1',newline='').read(); crlf='\r\n' in b; t=b.replace('\r\n','\n')
    for o,n in subs: assert t.count(o)==1,(p,o[:60],t.count(o)); t=t.replace(o,n)
    d=ST+'rebuild/include/'+p; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w',encoding='latin1',newline='').write(t.replace('\n','\r\n') if crlf else t)
hdr('libpk/CBankProcessor.h',(''' SDriverRecord();~SDriverRecord();bool Serialise(PKSerialiseCParser& parser); // 0x00C3BAF0, 0x00C3B960, 0x00C3B970
#endif
''',''' SDriverRecord();~SDriverRecord();bool Serialise(PKSerialiseCParser& parser); // 0x00C3BAF0, 0x00C3B960, 0x00C3B970
#endif
#ifdef FABLE_RETAIL_SDRIVERRECORD_NUMBER_CTOR
 SDriverRecord(unsigned long number);                                 // 0x00C3BAA0 (rows 0x00C3BAA0, 0x00C31560). Declaration only.
#endif
'''),('''#ifdef FABLE_RETAIL_CBANKDATA_RECORD_LISTS   // defined in''','''#ifdef FABLE_RETAIL_CDRIVERRECORDMAP
// Opt-in (rows 0x00C313C0, 0x00C31560): the driver list as the record readers use it, find or create by number (PKCAutoMap.h of libpk by its trace text).
// Descriptive; libpk has no PDB. No members of its own.
struct CDriverRecordMap:public CBankRecordList<SDriverRecord>{
 SDriverRecord*CreateEntry(const unsigned long*number);               // 0x00C31560
 SDriverRecord*Get(const unsigned long*number){if(SDriverRecord*record=FindByKey(*number))return record;return CreateEntry(number);}
};
#endif
#ifdef FABLE_RETAIL_CBANKDATA_RECORD_LISTS   // defined in'''))
BP='''#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
#define FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER
#define FABLE_RETAIL_SDRIVERRECORD_NAME
#define FABLE_RETAIL_CEVENTRECORD_ARRAY
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
'''
out('00c3baa0','''// SDriverRecord::SDriverRecord(unsigned long number) -- the driver record of a bank with its number: every other word and half-word zero, the name the shared empty text.
// Leaf: ??0SDriverRecord@@QAE@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3BAA0, 72 bytes. Caller: CDriverRecordMap::CreateEntry 0x00C31560 (`new SDriverRecord(*number)`).
// Reads the shared empty-text pointer 0x0139C900. The default constructor of the same record is 0x00C3BAF0. Descriptive name (libpk has no PDB or RTTI).
'''+BP+'''#define FABLE_RETAIL_SDRIVERRECORD_NUMBER_CTOR
#include "libpk/CBankProcessor.h"

SDriverRecord::SDriverRecord(unsigned long number)
    : m_number(number), m_sample(0), driverGroup(0), group(0), priority(0), loopCount(0), pitchSendFaders(0), gainSendFaders(0),
      gain(0), pitch(0), flagWord(0), pitchVar(0), minDist(0), maxDist(0), frequencyDivisor(0)
{
}
''')
t=get('00c31560'); j=t.index('// Retail:'); k=t.index('// The classes are named by address.')
b=t.index('            line << "d:'); e=t.index('\n',b)+1
out('00c31560','''// CDriverRecordMap::CreateEntry(const unsigned long* number) -- allocates a driver record for the number (a failed allocation raises the "EMEM" warning of PKCAutoMap.h line 40), adds it to the list and returns it.
// Leaf: ?CreateEntry@CDriverRecordMap@@QAEPAUSDriverRecord@@PBK@Z
// Flags: /O2 /Oy /W3 /EHsc
'''+t[j:k]+'''// Descriptive names (libpk has no PDB or RTTI): the record has the size and the fields of SDriverRecord, its constructor is 0x00C3BAA0. Caller: 0x00C313C0.
'''+BP+'''#define FABLE_RETAIL_SDRIVERRECORD_NUMBER_CTOR
#define FABLE_RETAIL_CDRIVERRECORDMAP
void* __cdecl operator new(unsigned int size);
#include "libpk/CBankProcessor.h"

SDriverRecord* CDriverRecordMap::CreateEntry(const unsigned long* number)
{
    SDriverRecord* record = new SDriverRecord(*number);
    if (!record) {
        {
            CString line;
'''+t[b:e]+'''            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    Add(record);
    return record;
}
''')
# ---- 00c313c0: the reader of the sample table fills a driver record
t=get('00c313c0'); i=t.index('// Callees: the map'); j=t.index('// Shape: the landed'); t=t[:i]+'''// Callees: the driver list's FindByKey (slot 17), CDriverRecordMap::CreateEntry 0x00C31560 (a record of 0x30 bytes, constructor 0x00C3BAA0),
//   CString::operator=(const char*) 0x00C0C200.
'''+t[j:]
i=t.index('#define FABLE_RETAIL_CSEGMENTFILE_PASS23'); j=t.index('struct SBankSampleRecord_00c313c0 {'); t=t[:i]+BP+'''#define FABLE_RETAIL_CDRIVERRECORDMAP
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#include "libpk/CBankProcessor.h"

'''+t[j:]
for o,n in (('    void*          m_key;                           // +0x104','    unsigned long  m_key;                           // +0x104 the number of the driver'),
 ('    void* key = record->m_key;\n    CAutoMapEntry_00c3baa0* entry = m_pData->m_samples.Get(&key);\n','    unsigned long number = record->m_key;\n    SDriverRecord* entry = static_cast<CDriverRecordMap&>(m_pData->m_drivers).Get(&number);\n'),
 ('class CLoadLog;\nstruct Callback','struct Callback'),('    long           m_268; ','    float          m_268; '),('    long           m_26c; ','    float          m_26c; ')):
    assert t.count(o)==1,o[:40]; t=t.replace(o,n)
i=t.index('void CBankSampleRecordReader::OnRecord'); b=t[i:]
for o,n in (('m_flags','flagWord'),('m_1c','gain'),('m_1e','pitch'),('m_1a','gainSendFaders'),('m_18','pitchSendFaders'),('m_10','priority'),('m_14','loopCount'),('m_22','pitchVar'),('m_24','minDist'),('m_28','maxDist'),('m_2c','frequencyDivisor'),('m_4','m_sample'),('m_c','driverGroup'),('m_e','group')):
    b=b.replace('entry->%s '%o,'entry->%s '%n)
t=t[:i]+b; out('00c313c0',t)
# ---- CODA sources
hdr('engine/CCoda3DSource.h',('#ifdef FABLE_RETAIL_SOUND_POSITION_WRAPPERS\n void SetPosition(const CCodaVector&);\n','''#ifdef FABLE_RETAIL_CCODA3DSOURCE_SETENVFXPARAMS
 void SetEnvFxParams(const _C3DSOURCEENVFX& params);       // 0x00C41E40; opt-in (rows 0x00C41E40, 0x00C4EA30): GameCODA SDK 2.10 Coda3DSource.obj. Declaration only.
#endif
#ifdef FABLE_RETAIL_SOUND_POSITION_WRAPPERS
 void SetPosition(const CCodaVector&);
'''))
hdr('engine/CCoda2DSource.h',('#ifdef FABLE_RETAIL_CCODA2DSOURCE_EFFECTIVEGAIN\n','''#ifdef FABLE_RETAIL_CCODA2DSOURCE_SETREVERBLEVEL
 void SetReverbLevel(int iLevel);                                      // opt-in (rows 0x00C44880, 0x00C4EA30): SDK 2.10 Coda2DSource.obj, public. Declaration only.
#endif
#ifdef FABLE_RETAIL_CCODA2DSOURCE_EFFECTIVEGAIN
'''))
F=(('m_param0','iEnvironment','int'),('m_param1','iEnvironmentHF','int'),('m_param2','iObstruction','int'),('m_param3','fObstructionLFRatio','float'),('m_param4','iOcclusion','int'),('m_param5','fOcclusionLFRatio','float'),('m_param6','iExclusion','int'),('m_param7','fExclusionLFRatio','float'),('m_spellScale','fRolloffFactor','float'),('m_param9','fAirAbsorptionFactor','float'))
B=('0x1000000','0x1000000','0x400000','0x400000','0x1400000','0x1400000','0x1000000','0x1000000','0x1000000','0x1000000')
out('00c41e40','''// CCoda3DSource::SetEnvFxParams(const _C3DSOURCEENVFX&) -- copy each environment effect parameter that changed into the source and raise the matching commit bits (0x1000000 for most, 0x400000 / 0x1400000 for obstruction / occlusion)
// Leaf: ?SetEnvFxParams@CCoda3DSource@@QAEXABU_C3DSOURCEENVFX@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C41E40, 368 bytes. `ret 4`, no callees.
// Name: GameCODA SDK 2.10 CODAApi.lib Coda3DSource.obj. Caller: 0x00C4EA30, which passes the EAX buffer properties of a source.
// Shape: every field is copied through a block-scoped local of its own type, `{ T v = params.f; if (m_EnvFx.f != v) { m_EnvFx.f = v; m_ffCommit |= bit; } }`.
// The float local is what lets VC7.1 hoist the flag load above the x87 store (`mov eax,[flags] ; fstp member ; or eax,bit`);
// an inline template setter (by value or const&), a float overload or a direct `if (m != p.F)` all store the float first.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODA3DSOURCE_SETENVFXPARAMS
#include "engine/CCoda3DSource.h"

void CCoda3DSource::SetEnvFxParams(const _C3DSOURCEENVFX& params)
{
'''+''.join('    { %s v = params.%s; if (m_EnvFx.%s != v) { m_EnvFx.%s = v; m_ffCommit |= %s; } }\n'%(t,n,n,n,b) for (o,n,t),b in zip(F,B))+'}\n')
out('00c44880','''// CCoda2DSource::SetReverbLevel(int iLevel) -- store the reverb level (+0x104) when it differs from the current one and mark it for the next commit (bit 14 of the update flags at +0x14)
// Leaf: ?SetReverbLevel@CCoda2DSource@@QAEXH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44880, 28 bytes. Callees: none.
// Name: GameCODA SDK 2.10 CODAApi.lib Coda2DSource.obj. Callers: 0x00C36040 and 0x00C4EA30 (at 0x00C4EEBD), the EAX room level of a 2D source.
#define FABLE_RETAIL_CCODA2DSOURCE_SETREVERBLEVEL
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CCoda2DSource.h"

void CCoda2DSource::SetReverbLevel(int iLevel)
{
    if (m_2D.iReverbLevel != iLevel) {
        m_2D.iReverbLevel = iLevel;
        m_Params.ffUpdate |= 0x4000;
    }
}
''')
t=get('00c4ea30')
i=t.index('// The occlusion parameter block an audio object takes'); j=t.index('class CAudioObject {'); t=t[:i]+t[j:]
i=t.index('class CLibpkObject1D8 '); j=t.index('class C2DAudioObject '); t=t[:i]+t[j:]
for o,n,c in (('    void SetRoom(long room);                            // 0x00C44880\n','',1),('SAudioEAXParameters   m_applied; ','_C3DSOURCEENVFX       m_applied; ',1),('        SAudioEAXParameters parameters;','        _C3DSOURCEENVFX parameters;',1),
 ('inline CLibpkObject1D8* As3D(CAudioObject* object) { return object->Is3D() ? static_cast<CLibpkObject1D8*>(object) : 0; }','inline CCoda3DSource* As3D(CAudioObject* object) { return object->Is3D() ? reinterpret_cast<CCoda3DSource*>(object) : 0; }',1),
 ('                CLibpkObject1D8* object = As3D(owner);\n                CCoda3DSource* source = reinterpret_cast<CCoda3DSource*>(object);\n','                CCoda3DSource* source = As3D(owner);\n',1),
 ('object->SetEAXParameters(parameters)','source->SetEnvFxParams(parameters)',1),('As2D(owner)->SetRoom(parameters.lRoom)','reinterpret_cast<CCoda2DSource*>(As2D(owner))->SetReverbLevel(parameters.iEnvironment)',1),
 ('#include "engine/CCoda3DSource.h"\n','#define FABLE_RETAIL_CCODA3DSOURCE_SETENVFXPARAMS\n#include "engine/CCoda3DSource.h"\n#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE\n#define FABLE_RETAIL_CCODA2DSOURCE_SETREVERBLEVEL\n#include "engine/CCoda2DSource.h"\n',1),
 ('SetEAXParameters 0x00C41E40 (the ten values at +0x1A4..+0x1C8)','SetEnvFxParams 0x00C41E40 (the ten values at +0x1A4..+0x1C8)',1),('and SetRoom 0x00C44880 (+0x104)','and CCoda2DSource::SetReverbLevel 0x00C44880 (+0x104)',1)):
    assert t.count(o)==c,(o[:60],t.count(o)); t=t.replace(o,n)
for o,n in (('lRoomHF','iEnvironmentHF'),('lRoom','iEnvironment'),('lObstruction','iObstruction'),('flObstructionLFRatio','fObstructionLFRatio'),('lOcclusion','iOcclusion'),('flOcclusionLFRatio','fOcclusionLFRatio'),('lExclusion','iExclusion'),('flExclusionLFRatio','fExclusionLFRatio'),('flRoomRolloffFactor','fRolloffFactor'),('flAirAbsorptionFactor','fAirAbsorptionFactor')):
    t=re.sub(r'\b(m_applied|parameters)\.%s\b'%o,r'\1.'+n,t)
out('00c4ea30',t)
# ---- texts of account C (R1 plan) that hold as they are, with the kit's name in the remark
def takeC(a,*subs):
    p=src(a); t=open(os.environ['N']+'/w/12r/'+p[p.index('rebuild/'):],encoding='latin1',newline='').read().replace('\r\n','\n')
    t=re.sub(r'// Naming \((?:R1|kit R1_LIST_OWNERS), 2026-12-24\): the self was','// Naming (kit C_ONE_12C, 2026-12-31): the self was',t)
    for o,n in subs: assert t.count(o)==1,(a,o[:60],t.count(o)); t=t.replace(o,n)
    out(a,t if t.endswith('\n') else t+'\n')
for a in '00c34010 00c34140 00c36650 00c37e80'.split(): takeC(a)
takeC('00c45030',('// Leaf: ??_GCPKVoiceHandle@@QAEPAXI@Z\n','// CPKVoiceHandle\'s deleting destructor\n// Leaf: ??_GCPKVoiceHandle@@QAEPAXI@Z\n// Retail: Fable.exe (TLC, VC7.1) @ 0x00C45030, 30 bytes. Calls the destructor 0x00C61C90, which 0x00C44D30 calls by this class. Descriptive (libpk has no PDB or RTTI).\n'))
# ---- CODA_SourceCreateQueue
put('00c359e0',('// Leaf: ?AudioObject_Play@@YGHPAUCAudioObject@@JJJ@Z','// Leaf: _CODA_SourceCreateQueue@16'),
 ('// _global::AudioObject_Play(CAudioObject* object, long a, long b, long c) -- libpk audio API: forwards three words to the object\'s bool member and returns its result as a BOOL','// CODA_SourceCreateQueue(CHANDLE hSource, unsigned int nBuffers, CQUEUECALLBACK pfnCallback, unsigned int nData) -- GameCODA C API: creates the buffer queue of a source'),
 ("Descriptive name (no PDB covers\n//   libpk): the catalog's `CExclusiveAssert_OnQuestItemUsed_Bool` is propagated. Caller: 0x00C49A36.","Name: GameCODA SDK 2.10, CODA.h.\n//   Caller: 0x00C49A36."),
 ("?Play@CAudioObject@@QAE_NJJJ@Z,\n//   which no row defined). The object parameter keeps this row's landed type (its self spelling names it).","?Play@CAudioObject@@QAE_NJJJ@Z,\n//   which no row defined)."),
 ('struct CAudioObject;\ntypedef void (FABLE_STDCALL *TCodaQueueCallback)(void*, const _CQUEUEDESC*, unsigned int);\n\nint __stdcall AudioObject_Play(CAudioObject* object, long a, long b, long c)\n{\n    return reinterpret_cast<CCodaSource*>(object)->CreateQueue((unsigned int)a, (TCodaQueueCallback)b, (unsigned int)c) ? 1 : 0;\n}',
  'typedef void (FABLE_STDCALL *CQUEUECALLBACK)(void*, const _CQUEUEDESC*, unsigned int);   // CODA.h\n\nextern "C" int FABLE_STDCALL CODA_SourceCreateQueue(void* hSource, unsigned int nBuffers, CQUEUECALLBACK pfnCallback, unsigned int nData)\n{\n    return static_cast<CCodaSource*>(hSource)->CreateQueue(nBuffers, pfnCallback, nData) ? 1 : 0;\n}'))
put('00c49820',('AudioObject_Play','CODA_SourceCreateQueue',2))
# ---- CInstance
t=get('00c388a0'); i=t.index('extern char* _afxPchNil;'); j=t.index('long CInstance_00c388a0::CheckFrameStreamer()')
t=t[:i]+'''#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"
#include "libpk/CInstance.h"

'''+t[j:]
for o,n in (('m_pFrameStreamer->IsReady()','m_pFrameStreamer->GetFreeFrameCount()'),('return m_pFrameStreamer->Stream();','return reinterpret_cast<long>(m_pFrameStreamer->GetFrame());'),('long ready = ','long frames = '),('if (!ready)\n        return ready;','if (!frames)\n        return frames;'),
 ('// 0x00C38F73; named by address.','// 0x00C38F73 (CInstance::Update). Class of libpk/CInstance.h; descriptive names (libpk has no PDB or RTTI).')):
    assert t.count(o)==1,o; t=t.replace(o,n)
t=t.replace('CInstance_00c388a0','CInstance'); out('00c388a0',t)
t=get('00c39af0'); i=t.index('#include "libpk/PKCProtectionInstance.h"')
t='''// CInstanceStopMailbox::GetCount() -- the number of messages in the queue (its slot 2), asked under the mailbox's lock
// Leaf: ?GetCount@CInstanceStopMailbox@@QAEJXZ
'''+t[t.index('// Retail: Fable.exe'):i].replace('The manifest label is propagated\n// garbage; the class is named by address.\n','CInstance::Update 0x00C38D60 calls it on the\n// stop channel (+0xD8). Descriptive name (libpk has no PDB or RTTI).\n')+'''#define FABLE_RETAIL_CINSTANCEMAILBOX_CTOR
#include "libpk/CInstanceMailboxes.h"

long CInstanceStopMailbox::GetCount()
{
    PKCProtectionInstance lock(&m_criticalSection);
    return m_pQueue->GetCount();
}
'''; out('00c39af0',t)
# ---- CCodaEAX
hdr('engine/CCodaEAX.h',(' enum EAX_MODE { EAX_SW, EAX_HW };\n','''#ifdef FABLE_RETAIL_CCODAEAX_SETEAXPARAMS
    int SetEAXParams(const GUID* pGuid, int id, void* pData, int size);   // 0x00C52980; opt-in (that row): SDK 2.10 CodaEAX.obj, public. Declaration only.
#endif
 enum EAX_MODE { EAX_SW, EAX_HW };
'''))
t=get('00c51a20'); i=t.index('#include "engine/EAXNativeTypes.h"'); j=t.index('extern "C" const GUID DSPROPSETID_EAX30_ListenerProperties;'); k=t.index('class CListenerState;'); m=t.index('void CEAXManager::QueueCommit(')
hd=t[:i]; guid=t[j:k]; body=t[m:]
for o,n in (('// CEAXManager::QueueCommit(_CHANGES* changes, CEAXVoice* voice)','// CCodaEAX::ProcessChanges(_CHANGES* changes, EAXSOURCE_tag* source)'),('// Leaf: ?QueueCommit@CEAXManager@@QAEXPAU_CHANGES@@PAUCEAXVoice@@@Z','// Leaf: ?ProcessChanges@CCodaEAX@@AAEXPAU_CHANGES@@PAUEAXSOURCE_tag@@@Z\n// Name: GameCODA SDK 2.10 CODAApi.lib CodaEAX.obj; engine/CCodaEAX.h declares it. The property setter 0x00C4F600 keeps its landed name.'),
 ('then this QueueCommit','then this function'),(' Name kept as landed (descriptive, libpk/CODA, no PDB/RTTI).','')):
    assert hd.count(o)==1,(o[:50],hd.count(o)); hd=hd.replace(o,n)
hd=re.sub(r'CEAXManager::SetVoiceProperty 0x00C51F00 and SetListenerProperty 0x00C52980','CCodaEAX::SetEAX4Source 0x00C51F00 and SetEAXParams 0x00C52980',hd)
body=body.replace('void CEAXManager::QueueCommit(_CHANGES* changes, CEAXVoice* voice)\n{\n','''void CCodaEAX::ProcessChanges(_CHANGES* changes, EAXSOURCE_tag* source)
{
    CEAXManager* const manager = reinterpret_cast<CEAXManager*>(this);
    CEAXVoice* const voice = reinterpret_cast<CEAXVoice*>(source);
''').replace('  SetEAXProperty(','  manager->SetEAXProperty(').replace(' SetEAXProperty(&',' manager->SetEAXProperty(&').replace('m_pListenerState','m_pEnvFX').replace('m_listenerProperties','m_EAX3State')
out('00c51a20',hd+'#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY\n#include "engine/CCodaEAX.h"\n\n'+guid+'''struct CEAXVoice;
struct CEAXManager {                                    // the landed name of the setter's class: the same object
    long SetEAXProperty(const GUID* propertySet, unsigned long id, CEAXVoice* voice, void* data, unsigned long size);   // 0x00C4F600
};

'''+body)
out('00c51eb0','''// CCodaEAX::SetEAX4FXSlot(unsigned int slot, unsigned int id, void* data, unsigned int size, EAXSOURCE_tag* source) -- write an EAX 4 effect-slot property through the listener and process the changes it returns
// Leaf: ?SetEAX4FXSlot@CCodaEAX@@AAEHIIPAXIPAUEAXSOURCE_tag@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C51EB0, 74 bytes, thiscall `ret 14h`, one local (`push ecx`).
// Name: GameCODA SDK 2.10 CODAApi.lib CodaEAX.obj, private: the same two calls in the same order on the same members; it returns 0 there, the
//   setter's result here. No direct caller in the image.
// Callees: CEAXListener::EAX4FXSlot 0x00C68F90 (rejects a slot of 4 or more with -3), ProcessChanges 0x00C51A20.
// Shape: the change list starts empty (`mov [esp+1Ch],0` between the pushes and the call), the result waits in edi over the
//   second call, which runs whatever the setter returned.
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"

int CCodaEAX::SetEAX4FXSlot(unsigned int slot, unsigned int id, void* data, unsigned int size, EAXSOURCE_tag* source)
{
    _CHANGES* changes = 0;
    int result = m_pEAXListener->EAX4FXSlot(slot, id, data, size, &changes);
    ProcessChanges(changes, source);
    return result;
}
''')
t=get('00c52980'); i=t.index('struct _CHANGES;\nclass CEAXListener {')
hd=t[:i]
for o,n in (('// Leaf: ?SetListenerProperty@CEAXManager@@QAEJPBXKPAXK@Z','// Leaf: ?SetEAXParams@CCodaEAX@@QAEHPBU_GUID@@HPAXH@Z\n// Name: GameCODA SDK 2.10 CODAApi.lib CodaEAX.obj, public: the same mode switch, the same three calls that make the environment, the same tail call in\n//   hardware mode; the SDK body goes on with SetEAX4FXSlot, this one calls the listener and ProcessChanges itself.'),
 ('// CEAXManager::SetListenerProperty(const void* set, unsigned long id, void* data, unsigned long size)','// CCodaEAX::SetEAXParams(const GUID* pGuid, int id, void* pData, int size)'),('QueueCommit 0x00C51A20\n','ProcessChanges 0x00C51A20\n'),
 ('// The catalog label "NormalizeProjectionAndSerialize" is propagated; descriptive name (libpk, no PDB/RTTI); "listener"\n// is inferred from the null voice handed to the effect and to QueueCommit.\n',''),('`dirty` is homed in the unused `set` slot','`changes` is homed in the unused `pGuid` slot'),
 ('#include "engine/CodaEnvironment.h"\n','#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS\n#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY\n#define FABLE_RETAIL_CCODAEAX_SETEAXPARAMS\n#include "engine/CodaEnvironment.h"\n'),('#include "engine/CCodaContext.h"                        // CODA 0x0143BB58\n','#include "engine/CCodaContext.h"                        // CODA 0x0143BB58\n#include "engine/CCodaEAX.h"\n#include "engine/CEAXListener.h"\n')):
    assert hd.count(o)==1,(o[:60],hd.count(o)); hd=hd.replace(o,n)
out('00c52980',hd+'''int CCodaEAX::SetEAXParams(const GUID* pGuid, int id, void* pData, int size)
{
    int result = 0;
    switch (m_iMode) {
    case EAX_SW: {
        if (!m_pEnvFX) {
            m_pEnvFX = CODA.CreateEnvironment();
            m_pEnvFX->SetParams(m_EnvState);
            m_pEnvFX->Commit();
        }
        _CHANGES* changes = 0;
        result = m_pEAXListener->EAX4FXSlot(0, id, pData, size, &changes);
        ProcessChanges(changes, 0);
        break;
    }
    case EAX_HW:
        result = ((CCodaSystem&)CODA.GetSal()).SetEAXProperty(pGuid, id, pData, size);
        break;
    }
    return result;
}
''')
# ---- the voices: CSalBaseVoice / CSalSwBaseVoice from the shared headers
BV='#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS\n#include "engine/CSalBaseVoice.h"\n#include "engine/CodaSourceTypes.h"\n'
SW='#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS\n#include "engine/CSalSwBaseVoice.h"\n#include "engine/CodaSourceTypes.h"\n'
SDK='// Name: GameCODA SDK 2.10 CODAApi.lib; engine/%s.h declares the class.\n'
FLD=(('m_flags','m_ffStatus'),('m_envLevel','m_fLevelEnvGain'),('m_envDelta','m_fLevelEnvDelta'),('m_envCounter','m_nLevelEnvFrames'),('m_vibratoUp','m_fPitchLFODeltaUp'),('m_vibratoDown','m_fPitchLFODeltaDown'),
 ('m_vibratoCounter','m_nPitchLFOFrames'),('m_vibratoPeriod','m_nPitchLFOFrameCount'),('SecondsToMixBlocks','TimeToFrames'),('ExponentialDecayStep','CalcExpDelta'),('OctaveRampStep','CalcPitchDelta'),('LinearRampStep','CalcLinearDelta'),
 ('->delay','->fDelay'),('->attack','->fAttack'),('->hold','->fHold'),('->decay','->fDecay'),('->sustain','->fSustain'),('->release','->fRelease'))
def voice(a,start,hd,leaf=None,extra=(),cls='CSalBaseVoice',pre=''):
    t=get(a); i=t.index(start); b=t[i:]
    c=''.join(l+'\n' for l in t[:i].split('\n') if l.startswith('//'))
    for o,n in extra: assert b.count(o),(a,o); b=b.replace(o,n)
    for o,n in FLD: b=re.sub(r'(?<!\w)'+re.escape(o)+r'(?!\w)' if o[0]!='-' else re.escape(o)+r'(?!\w)',n.replace('\\','\\\\'),b)
    for o,n in FLD:
        if o[0]!='-': c=re.sub(r'(?<![\w:?])'+re.escape(o)+r'(?!\w)',n.replace('\\','\\\\'),c)
    if leaf:
        c=re.sub(r'(?m)^// Leaf: .*$',lambda m:'// Leaf: '+leaf+'\n'+(SDK%cls).rstrip('\n'),c); assert leaf in c
    out(a,c+pre+hd+'\n'+b.rstrip('\n')+'\n')
VO='''struct SEnvelopeParams : _CLEVELENVELOPE {};             // the landed names of 0x00C59C20 0x00C59E20 0x00C59FC0: the same records
struct SVibratoParams : _CPITCHLFO {};
class CCodaVoice : public CSalBaseVoice {
public:
    %s
};
'''
VB='struct SVibratoParams : _CPITCHLFO {};\n'; EN=VO[:VO.index(VB)]
VE=VO.replace(VB,'').replace('0x00C59E20 0x00C59FC0: the same records','0x00C59E20: the same record'); VV=VO.replace(EN,'').replace(VB,'struct SVibratoParams : _CPITCHLFO {};                   // the landed name of 0x00C59FC0: the same record\n')
E1='void StartEnvelope(const SEnvelopeParams* env);                              // 0x00C59C20'
E2='bool UpdateEnvelopeStages(const SEnvelopeParams* env, bool recompute);       // 0x00C59E20'
E3='void StartVibrato(const SVibratoParams* vib);                                // 0x00C59FC0'
voice('00c59c20','void CCodaVoice::StartEnvelope',BV+'\n'+VE%E1)
voice('00c59e20','bool CCodaVoice::UpdateEnvelopeStages','#define FABLE_RETAIL_CSALBASEVOICE_CALCLINEARDELTA\n'+BV+'\n'+VE%E2)
voice('00c59fc0','void CCodaVoice::StartVibrato',BV+'\n'+VV%E3,extra=(('SetVibrato(vib)','UpdatePitchLFO(vib)'),))
voice('00c59c60','void CCodaVoice::SetVibrato',BV.replace('PASS22_CSALSW_CALCPARAMS\n','PASS22_CSALSW_CALCPARAMS\n#include <math.h>\n'),'?UpdatePitchLFO@CSalBaseVoice@@IAEXPBU_CPITCHLFO@@@Z',
  (('CCodaVoice::SetVibrato(const SVibratoParams* vib)','CSalBaseVoice::UpdatePitchLFO(const _CPITCHLFO* vib)'),('->rate','->fFrequency'),('->depth','->fPitchModulation'),('m_pitchScale','m_fPitchLFOPitch')))
voice('00c59d40','float __cdecl LinearRampStep','#define FABLE_RETAIL_CSALBASEVOICE_CALCLINEARDELTA\n#include "engine/CSalBaseVoice.h"\n','?CalcLinearDelta@CSalBaseVoice@@KAMMMM@Z',(('float __cdecl LinearRampStep','float CSalBaseVoice::LinearRampStep'),))
hdr('engine/CSalBaseVoice.h',(' static int FABLE_CDECL TimeToFrames(float);\n',''' static int FABLE_CDECL TimeToFrames(float);
#ifdef FABLE_RETAIL_CSALBASEVOICE_CALCLINEARDELTA
 static float FABLE_CDECL CalcLinearDelta(float,float,float); // 0x00C59D40
#endif
'''))
INT='extern "C" double __cdecl exp(double value);\nextern "C" double __cdecl log(double value);\n#pragma intrinsic(exp, log)\n'
voice('00c59d80','float __cdecl ExponentialDecayStep',INT+BV,'?CalcExpDelta@CSalBaseVoice@@KAMMM@Z',(('float __cdecl ExponentialDecayStep','float CSalBaseVoice::ExponentialDecayStep'),))
voice('00c59de0','float __cdecl OctaveRampStep','extern "C" double __cdecl pow(double x, double y);\n#pragma intrinsic(pow)\n'+BV,'?CalcPitchDelta@CSalBaseVoice@@KAMMMM@Z',(('float __cdecl OctaveRampStep','float CSalBaseVoice::OctaveRampStep'),))
voice('00c5a480','bool CCodaVoice::UpdateEnvelope(',SW+'\n'+VE%E2,'?CalcLevelEnvelope@CSalSwBaseVoice@@IAE_NPBU_CLEVELENVELOPE@@_N@Z',
  (('CCodaVoice::UpdateEnvelope(const SEnvelopeParams* env','CSalSwBaseVoice::CalcLevelEnvelope(const _CLEVELENVELOPE* env'),('return UpdateEnvelopeStages(env,','return reinterpret_cast<CCodaVoice*>(this)->UpdateEnvelopeStages(static_cast<const SEnvelopeParams*>(env),')),'CSalSwBaseVoice')
voice('00c5a700','bool CCodaVoice::UpdatePitchEnvelopeStages','extern "C" double __cdecl pow(double x, double y);\n#pragma intrinsic(pow)\n'+SW,'?CalcMultiFuncEnvelope@CSalSwBaseVoice@@AAE_NPBU_CMULTIFUNCENVELOPE@@_N@Z',
  (('CCodaVoice::UpdatePitchEnvelopeStages(const SPitchEnvelopeParams* env','CSalSwBaseVoice::CalcMultiFuncEnvelope(const _CMULTIFUNCENVELOPE* env'),('->depth','->fPitchScale'),('->secondDepth','->fFilterCutOff'),('m_pitchScale','m_fMultiEnvPitch'),
   ('m_pitchStep','m_fMultiEnvPitchDelta'),('m_secondScale','m_fMultiEnvCutoff'),('m_secondStep','m_fMultiEnvCutoffDelta'),('m_pitchCounter','m_nMultiEnvFrames')),'CSalSwBaseVoice')
# ---- the buffer's description: CSalBuffer.h
t=get('00c44460'); i=t.index('struct SBufferDesc {'); j=t.index('#define FABLE_RETAIL_PASS22_CCODA3D_CREATE'); t=t[:i]+t[j:]
for o,n in (('    CSoundBuffer* buffer = reinterpret_cast<CSoundBuffer*>(pBuffer);\n    SBufferDesc format = *buffer->GetDesc();\n','    _CBUFFERDESC format = pBuffer->GetDesc();\n'),('m_Format = format.Format;','m_Format = reinterpret_cast<const CQUEUEFORMAT&>(format);   // its first three words'),
            ('!= format.Format.ffFormat','!= format.ffFormat'),('!= format.Format.nChannels','!= format.nChannels')): assert t.count(o)==1,o; t=t.replace(o,n)
out('00c44460',t)
D=(('m_state','ffFormat'),('m_numChannels','nChannels'),('m_sampleRate','nSamplesPerSec'),('m_dataBytes','cbSize'),('m_playOffset','cbLoopStart'),('m_prefetchBytes','cbLoopEnd'),('m_pSource','pvData'))
t=get('00c5a5b0'); i=t.index('struct SBufferDesc {'); j=t.index('void CSalSwBaseVoice::ConvertFormat'); t=t[:i]+t[j:]
for o,n in (('const SBufferDesc* desc = reinterpret_cast<const CSoundBuffer*>(m_pcBuffer)->GetDesc();','const _CBUFFERDESC* desc = &m_pcBuffer->GetDesc();'),('#include "engine/CSalSwBaseVoice.h"\n','#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26\n#include "engine/CSalBuffer.h"\n#include "engine/CSalSwBaseVoice.h"\n')): assert t.count(o)==1,o; t=t.replace(o,n)
i=t.index('#define')
for o,n in D: t=t[:i]+re.sub(r'(?<!\w)'+o+r'(?!\w)',n,t[i:])
out('00c5a5b0',t)
t=get('00c5b300'); i=t.index('class CSoundBuffer;\nstruct SBufferDesc {'); j=t.index('class CircularQueue {'); t=t[:i]+t[j:]
for o,n in (('entry->GetDesc()->m_prefetchBytes','entry->GetDesc().cbLoopEnd'),('*reinterpret_cast<const CSalBuffer*>(entry)','*entry'),('*reinterpret_cast<const CSalBuffer*>(sound->m_pBuffer)','*sound->m_pBuffer'),
            ('#include "engine/CSalSwBaseVoice.h"\n','#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26\n#include "engine/CSalBuffer.h"\n#include "engine/CSalSwBaseVoice.h"\n')): assert t.count(o)==1,o; t=t.replace(o,n)
i=t.index('#define'); t=t[:i]+t[i:].replace('CSoundBuffer','CSalBuffer'); out('00c5b300',t)
# ---- the word array of a sample table entry
t=get('00c31660'); i=t.index('struct CAutoDeleteArray_00c3b7a0 {'); j=t.index('struct CEntry_00c31710 {'); t=t[:i]+t[j:]
t=t.replace('class CString { public:','#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG\n#include "libpk/PKCAutoDeleteArray.h"\n\nclass CString { public:',1).replace('CAutoDeleteArray_00c3b7a0','PKCAutoDeleteArray<unsigned long>'); out('00c31660',t)
# ---- the grid
hdr('libpk/CGridCursorOwners.h',('''                              const C2DVector* offset);
''','''                              const C2DVector* offset);
#ifdef FABLE_RETAIL_CGRIDCURSOR_SCALECELLOFFSET
C2DVector* __fastcall ScaleCellOffset(C2DVector* destination, const C2DVector* source, float scale);   // 0x00C46F20; descriptive, as AddCellOffset 0x00C46E70
#endif
'''))
t=get('00c466f0')
for o,n in (('#include "libpk/CRegionVisitors.h"\n','#define FABLE_RETAIL_CREGIONMAP_NODES\n#define FABLE_RETAIL_CGRIDCURSOR_SCALECELLOFFSET\n#include "libpk/CRegionVisitors.h"\n#include "libpk/CGridCursorOwners.h"      // AddCellOffset, ScaleCellOffset\n'),
 ('CGridVector* __fastcall ScaleGridVector(CGridVector*, const CGridVector*, float); // 0x00C46F20\n',''),('CGridVector* __fastcall AddGridVector(CGridVector*, const CGridVector*, const CGridVector*); // 0x00C46E70\n',''),('ScaleGridVector(','ScaleCellOffset(')): assert t.count(o)==1,o; t=t.replace(o,n)
t=re.sub(r'AddGridVector\(&(\w+), &base, &value\)',r'AddCellOffset(reinterpret_cast<CGridCellKey*>(&\1), reinterpret_cast<const CGridCellKey&>(base), &value)',t); assert 'AddGridVector' not in t; out('00c466f0',t)
out('00c46f20','''// ScaleCellOffset(C2DVector* destination, const C2DVector* source, float scale) -- the scaled vector, written to the destination, which is returned
// Leaf: ?ScaleCellOffset@@YIPAVC2DVector@@PAV1@PBV1@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46F20, fastcall, `ret 4`.
// Descriptive name (libpk is in no PDB): in the form of its neighbour AddCellOffset 0x00C46E70, beside which CRegionCollector::Visit 0x00C466F0 calls it.
//   It was C2DVector_operator_mul_assign, which it is not: the source is a parameter of its own and stays as it is.
// Shape: Y is computed before X is stored, so source and destination may be the same vector.
#define FABLE_RETAIL_CGRIDCURSOR_SCALECELLOFFSET
#include "libpk/CGridCursorOwners.h"

C2DVector* __fastcall ScaleCellOffset(C2DVector* destination, const C2DVector* source, float scale)
{
    float y = scale * source->Y;
    destination->X = scale * source->X;
    destination->Y = y;
    return destination;
}
''')
t=get('00c73a00'); i=t.index('class CString {'); j=t.index('    if (g_ForceTestTone)')
c=t[:i]
for o,n in (('// CString_00c73a00::ClassifyAudioExtension() --','// ClassifyAudioExtension(const CString& name) --'),('// Leaf: ?ClassifyAudioExtension@CString_00c73a00@@','// Leaf: ?ClassifyAudioExtension@@YIJABVCString@@@Z')): assert c.count(o)==1,o; c=c.replace(o,n)
c=re.sub(r'The row\'s own descriptive name and module are kept: whether it is a\n//   CString member or a libpk helper taking the string in ecx cannot be read from the bytes\.','The descriptive name is the one that\n//   the caller 0x00C73AF0 and libpk/IAudioStream.h have; whether it is a member or a function that takes the string in ecx cannot be read from the bytes.',c); assert 'the caller 0x00C73AF0 and libpk' in c
b=t[j:]; assert b.count('SafeStrlen(m_pchData)')==1 and b.count('= Right(4)')==1
b=b.replace('SafeStrlen(m_pchData)','CString::SafeStrlen(name.m_pchData)').replace('= Right(4)','= name.Right(4)')
k=c.index('extern bool g_ForceTestTone'); c=c[:k]+'#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23\n#include "libpk/IAudioStream.h"\n'+c[k:]
out('00c73a00',c.rstrip('\n')+'\n\nlong __fastcall ClassifyAudioExtension(const CString& name)\n{\n'+b)
# ---- libpk/CAmbientEventItem.h: the destructor of the voice handle
hdr('libpk/CAmbientEventItem.h',('''class CPKVoiceHandle {
public:
''','''class CPKVoiceHandle {
public:
#ifdef FABLE_RETAIL_CPKVOICEHANDLE_DTOR          // opt-in (row 0x00C45030): out of line in Fable.exe, 0x00C61C90. Declaration only.
    ~CPKVoiceHandle();
#endif
'''))
out('00c45030','''// CPKVoiceHandle's deleting destructor
// Leaf: ??_GCPKVoiceHandle@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C45030, 30 bytes. No reference in the image: CAmbientEmitter::ClearEvents 0x00C44D30 expands it.
// Name: descriptive (libpk has no PDB or RTTI). It calls the destructor 0x00C61C90, which 0x00C44D30 calls by this class.
//   It was ?ScalarDeletingDestructor_00c45030@T@@QAEPAXI@Z, a stand-in.
#define FABLE_RETAIL_CPKVOICEHANDLE_DTOR
#include "libpk/CAmbientEventItem.h"

void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC

namespace {
// Fidelity: scaffolding, not retail: a delete makes this object emit the deleting destructor. File-local; never called.
void Delete(CPKVoiceHandle* object)
{
    delete object;
}
}
''')
# ---- comments that still say an old name
def cur(a): return open(ST+src(a)[src(a).index('rebuild/'):],encoding='latin1',newline='').read().replace('\r\n','\n') if os.path.exists(ST+src(a)[src(a).index('rebuild/'):]) else get(a)
def com(a,*subs):
    t=cur(a)
    for o,n in subs: assert t.count(o)==1,(a,o[:80],t.count(o)); t=t.replace(o,n)
    out(a,t)
VM='// GameCODA voice model (no PDB/RTTI; names descriptive). CCodaVoice = the voice base ('; VN='// GameCODA voice model (CSalBaseVoice of the SDK; CCodaVoice in the rows with an older name) = the voice base ('
C59='CSalSwBaseVoice::CalcLevelEnvelope 0x00C5A480'
com('00c59c20',(VM,VN),('has no PDB/RTTI: class and member names are descriptive.','has no PDB/RTTI: the name of this row is descriptive; the members are those of the SDK class CSalBaseVoice.'))
com('00c59c60',(VM,VN),('// CCodaVoice::SetVibrato(const SVibratoParams* vib) --','// CSalBaseVoice::UpdatePitchLFO(const _CPITCHLFO* vib) --'),('is propagated; descriptive names (GameCODA), the\n// sibling-established CCodaVoice spelling (landed StartVibrato 0x00C59FC0 calls this row as CCodaVoice::SetVibrato).','is propagated. It was CCodaVoice::SetVibrato.'))
com('00c59d40',(' this is the GameCODA (Sensaura\n// "CODA") audio library beside libpk (no PDB/RTTI): descriptive name.',' this is the GameCODA (Sensaura\n// "CODA") audio library beside libpk. SalBaseVoice.obj of the SDK has these 60 bytes under this name. It was LinearRampStep.'))
com('00c59d80',('is a propagated catalog name; descriptive name (GameCODA, no PDB).','is a propagated catalog name. It was ExponentialDecayStep.'))
com('00c59de0',('is a propagated catalog name; descriptive name (GameCODA\n// audio library, no PDB/RTTI).','is a propagated catalog name. It was OctaveRampStep.'))
com('00c59e20',('the landed caller CCodaVoice::UpdateEnvelope 0x00C5A480','the landed caller '+C59))
com('00c59fc0',('compute its rate and depth through SetVibrato','compute its rate and depth through UpdatePitchLFO'),('call SetVibrato ;','call UpdatePitchLFO ;'),("0x00C59C60 is agent441's CCodaVoice::SetVibrato","0x00C59C60 is CSalBaseVoice::UpdatePitchLFO"))
com('00c5a480',(VM,VN),('// CCodaVoice::UpdateEnvelope(const SEnvelopeParams* env, bool recompute) --','// CSalSwBaseVoice::CalcLevelEnvelope(const _CLEVELENVELOPE* env, bool recompute) --'),('is propagated; descriptive name (GameCODA, no PDB).','is propagated. It was CCodaVoice::UpdateEnvelope.'))
com('00c5a700',('// CCodaVoice::UpdatePitchEnvelopeStages(const SPitchEnvelopeParams* env, bool recompute) --','// CSalSwBaseVoice::CalcMultiFuncEnvelope(const _CMULTIFUNCENVELOPE* env, bool recompute) --'),('// Identity (descriptive; GameCODA has no PDB or RTTI): the pitch-envelope','// Identity (it was CCodaVoice::UpdatePitchEnvelopeStages): the pitch-envelope'))
com('00c5a5b0',('The buffer description is still read through the landed\n//   stand-in spelling ?GetDesc@CSoundBuffer@@QBEPBUSBufferDesc@@XZ of 0x00C3C4A0 (its own cut; the format test 1 = 16-bit, 2 = 8-bit).','The buffer description is read through\n//   CSalBufferBase::GetDesc 0x00C3C4A0 (engine/CSalBuffer.h; the format 1 = 16-bit, 2 = 8-bit).'))
com('00c44460',("0x00C3C4A0 (this row's landed spelling CSoundBuffer::GetDesc kept; returns buffer + 0x10; the","0x00C3C4A0 (CSalBufferBase::GetDesc; returns buffer + 0x10; the"))
com('00c5b300',(' and the buffer the stand-in CSoundBuffer (GetDesc\n//   0x00C3C4A0). These declarations are copied unchanged from the landed row 0x00C5B300 (CSoftwareVoice_AdvanceBuffer_00c5b300.cpp);\n','. The buffer is engine/CSalBuffer.h (GetDesc 0x00C3C4A0).\n//   The declarations of the stand-ins are those of the landed row (CSoftwareVoice_AdvanceBuffer_00c5b300.cpp);\n'),('(CCodaSource / CCodaBufferQueue / CSalBuffer) with the wave','(CCodaSource / CCodaBufferQueue) with the wave'))
for a,o,n,m in (('00c34010','SetVectorB','CODA_3DSourceSetVelocity','SetVelocity'),('00c34140','SetVectorC','CODA_3DSourceSetConeDirection','SetConeDirection')):
    com(a,('// global::%s(object, vector) --'%o,'// %s(CHANDLE hSource, const CVECTOR* vector) --'%n),('Existing namespace/callee spelling from00c41c40 retained as descriptive binding only; no original camera identity claimed.','GameCODA SDK 2.10 C API, CODA.h; the setter is CCoda3DSource::%s.'%m))
com('00c4ea30',('called by the landed QueueCommit\n// 0x00C51A20','called by CCodaEAX::ProcessChanges\n// 0x00C51A20'))
# ---- 0x00C73AF0 held a second body of ClassifyAudioExtension; its home is 0x00C73A00
t=get('00c73af0'); i=t.index('extern bool g_ForceTestTone;\nlong __fastcall ClassifyAudioExtension('); j=t.index('#define PK_REPORT_ERROR(')
out('00c73af0',t[:i]+'// ClassifyAudioExtension, 0x00C73A00, is declared in the header; its body stands in the row of that address.\n'+t[j:])
