import re,glob,os
D='SCRATCH/lanes/CD2/n3/'; B=D+'st/rebuild/'; S=B+'src/compiled/00/'
def P(r): 
    f=glob.glob(S+'c?/*_%s.cpp'%r); assert len(f)==1,(r,f); return f[0]
R=lambda p:open(p,newline='',errors='surrogateescape').read()
def W(p,t): open(p,'w',newline='',errors='surrogateescape').write(t if t.endswith('\n') else t+'\n')
def sub(t,a,b,n=1): assert t.count(a)==n,(a[:90],t.count(a)); return t.replace(a,b)
def head(t):
    L=t.split('\n'); i=0
    while i<len(L) and (L[i].startswith('//') or not L[i].strip()): i+=1
    return '\n'.join(L[:i]).rstrip('\n')+'\n'
def ed(r,*ps):
    p=P(r); t=R(p)
    for a,b in ps: t=sub(t,a,b)
    W(p,t)
# a member of the same name hides the function: the prepared text called itself
ed('00c10dd0',('    SetRolloffCurve(curve);   // the landed callee view takes the same stack word','    ::SetRolloffCurve(curve);'))
ed('00c12140',('struct CPhysicalPlayer;\nstruct CSoundEvent;','#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG\nstruct CPhysicalPlayer;\nstruct CSoundEvent;'))
p=P('00c12880'); t=R(p); i=t.index('struct CSoundEventPool {'); j=t.index('#include "libpk/CAudioResources.h"')
t=t[:i]+'#include "libpk/PKCFrallocStatic.h"\nstruct CSoundEventPool : PKCFrallocStatic<CSoundEvent> {   // +0x5c; Get 0x00C13620\n    unsigned long GetCount() const { return m_count; }\n};\n\n'+t[j:]; t=sub(t,'   // 0x00C1C6A0\n\n',''); t=sub(t,'    unsigned char _pad2[0x758];','    unsigned char _pad2[0x7bc - 0x5c - sizeof(CSoundEventPool)];'); W(p,t)
# music player
ed('00c15aa0',('// CTarget_00c08a80::Update()','// CSoundPlayer::UpdateInstances()'),('?Update@CTarget_00c08a80@@QAEXXZ\n// Vendor naming V2','?UpdateInstances@CSoundPlayer@@QAEXXZ\n// Vendor naming V2'),
 ('class CInstanceManager { public:\n    bool Update();                         // 0x00C2D2D0','struct CInstanceManager {\n    void StopAll();                        // 0x00C2D2D0'),('struct CTarget_00c08a80 {','class CSoundPlayer { public:'),('    CInstanceManager* m_pTarget;                // +0x8\n    void Update();','    CInstanceManager* Instances;                // +0x8\n    void UpdateInstances();'),
 ('void CTarget_00c08a80::Update()','void CSoundPlayer::UpdateInstances()'),('    if (m_pTarget)\n        m_pTarget->Update();','    if (Instances)\n        Instances->StopAll();'))
W(P('00c2d2d0'),'''// CInstanceManager::StopAll() -- fades every instance out at once, then lets the idle ones run to their end.
// Leaf: ?StopAll@CInstanceManager@@QAEXXZ
// Name: descriptive (libpk has no PDB or RTTI). The only caller is CSoundPlayer::UpdateInstances 0x00C15AA0.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D2D0: FadeOutAll 0x00C2D210 with 0, then a tail jump to StartIdleInstances 0x00C2D160.
#define FABLE_RETAIL_CINSTANCEMANAGER_STATE
#include "libpk/CInstanceManager.h"

void CInstanceManager::StopAll()
{
    FadeOutAll(0.0f);
    StartIdleInstances();
}
''')
W(P('00c2d7b0'),'''// CAudioFormat::CheckPlayable() -- 0 for a plain or unknown codec, -1 for the codecs 1 and 2.
// Leaf: ?CheckPlayable@CAudioFormat@@QAEJXZ
// Name: descriptive (libpk has no PDB or RTTI). The label CTCInventory_CheckSlotTypeNegative was propagated.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D7B0, 22 bytes: movzx eax,word ptr [ecx+0Eh] ; sub eax,0 ; je ; dec eax ; je ; dec eax ; jne ; or eax,-1 ; ret ; xor eax,eax ; ret.
#define FABLE_RETAIL_CAUDIOFORMAT_CHECKPLAYABLE_DECL
#include "libpk/CAudioFormat.h"

long CAudioFormat::CheckPlayable()
{
    switch (m_codec) {
    case 0:  return 0;
    case 1:  return -1;
    case 2:  return -1;
    default: return 0;
    }
}
''')
ed('00c15d50',('    if (!m_pStats->GetCurrentInfo(&hits, &extra, &total))','    if (!(unsigned char)m_pStats->GetCurrentInfo(&hits, &extra, &total))'),('struct CInstanceManager { bool GetCurrentInfo(long* hits, long* extra, long* total); };','struct CInstanceManager { int GetCurrentInfo(long* hits, long* extra, long* total); };'))
ed('00c15ea0',('struct CTCGraphicAppearanceSprite_00c15c00 {\n    void Update();\n};\n\n',''),('    float Pitch;  // +0x14\n','    float Pitch;  // +0x14\n    void UpdatePitch();  // 0x00C15C00\n'),('    reinterpret_cast<CTCGraphicAppearanceSprite_00c15c00*>(this)->Update();','    UpdatePitch();'))
ed('00c11330',('#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE\n','#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE\n#define FABLE_RETAIL_CSOUNDEVENTMANAGER_ASSIGN_PENDING\n'),('                        // 0x00C10CD0\n',''))
ed('00c35d50',('#define FABLE_RETAIL_CCODASOURCE_QUEUE_API\n','#define FABLE_RETAIL_CCODASOURCE_QUEUE_API\n#define FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING\n'),('struct CTarget_00c43e20;\n\n',''),('    CTarget_00c43e20*      m_pTarget;              // +0x78\n    bool SetTarget(CTarget_00c43e20* target);      // 0x00C43E20\n','    void*                  m_pTarget;              // +0x78\n'),('        owner->SetTarget(0);','        reinterpret_cast<CCodaSource*>(owner)->SetBuffer(0);   // 0x00C43E20'))
# deleting destructor of the sound system
p=P('00c0a6b0'); h=head(R(p)); i=h.index('// Shape:'); W(p,h[:i]+'''// Shape: a thin row of the constructor 0x00C094A0, which stores the class table 0x012B1E24: its object holds this function with the other slots' real names.
// Flags: /EHsc
#include "../src/compiled/00/c0/CSoundSystem_CSoundSystem_00c094a0.cpp"
''')
# the virtual player: its own class and record in place of a foreign class
import re as _re
for r in ('00c20880','00c20950','00c20b00'):
    p=P(r); t=R(p)
    t=sub(t,'struct CSampleSource;\nstruct SPlayRequest;\nstruct CWeaponDrawState { void Initialize(CSampleSource const*, SPlayRequest const*, float); };\n','#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33\n#include "libpk/CVirtualPlayer.h"\n')
    i=t.index('struct SEventLevel {'); j=t.index('};\n',i)+3; t=t[:i]+t[j:].lstrip('\n')
    i=t.index('struct CVirtualPlayer : CSoundPlayer {'); j=t.index('};\n',i)+3; t=t[:i]+t[j:].lstrip('\n')
    t=t.replace('SEventLevel','SSamplePlaybackPosition')
    t=sub(t,'long sample = reinterpret_cast<long>(reinterpret_cast<CSampleRef*>(&m_sample)->GetSample());','CSample* sample = m_sample.GetSample();')
    t=_re.sub(r'reinterpret_cast<CWeaponDrawState\*>\(&m_virtualPlayer\)->Initialize\(.*?reinterpret_cast<SPlayRequest const\*>\(&m_level\), ','m_virtualPlayer.Start(sample, &m_level, ',t)
    W(p,t)
# the caps call of the SDK
for r in ('00c1c0b0','00c1c030'):
    p=P(r); t=R(p)
    i=t.index('struct CDefaultSettings {'); j=t.index('void __stdcall CODA_GetCaps'); k=t.index('\n',j)+1
    t=t[:i]+'#define FABLE_RETAIL_CODA_API\n#include "engine/CodaPositionApi.h"\n#include "engine/CodaCaps.h"\n'+t[k:]
    t=sub(t,'    CDefaultSettings settings;\n    CODA_GetCaps(&settings);\n','    _CCAPS caps;\n    CODA_GetCaps(&caps);\n')
    t=t.replace('settings.Rate','caps.SWMixer.nSamplesPerSec').replace('settings.Base','caps.SWMixer.nFrameSamples')
    W(p,t)
# the stream load handler: the bank with its own class
p=P('00c267e0'); t=R(p)
i=t.index('struct SSampleFormat {'); j=t.index('class CSampleHeader {'); t=t[:i]+t[j:]
t=sub(t,'    long GetFormat(SSampleFormat* format, unsigned long size);   // 0x00C356F0\n    long FillPlayParameters(CSoundPlayParameters* params);       // 0x00C35770\n','    long GetFormat(SAudioFormatDesc* format, void* data) const;  // 0x00C356F0\n    long FillPlayParameters(CSoundPlayParameters& params) const; // 0x00C35770\n')
i=t.index('struct CSample;\nclass CSoundDriver;'); j=t.index('struct CSoundEventManager;\n\nclass CPooledResource'); t=t[:i]+t[j:]
i=t.index('class PKCHandleBasedMemoryPool {'); j=t.index('class CSampleHeader {'); _pool=t[i:j]
t=t[:i]+_pool+'#define FABLE_RETAIL_BANK_CLASS\n#define FABLE_RETAIL_SAMPLE_CLASSES\n#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32\n#define FABLE_RETAIL_CAUDIOFORMAT_DEFAULT_CTOR\n#include "libpk/CStreamSoundBank.h"\n#include "libpk/CPKVoiceParams.h"\n\nstruct SAudioFormatDesc;                                    // the record of CAudioFormat, as 0x00C356F0 is declared\n\n'+t[j:]
t=sub(t,'    void StartSound(CSoundDriver* driver, long flags, long* a, long* b);   // 0x00C12CD0\n','    CSoundEvent* StartEvent(CDriver* driver, long flags, const CPKVoiceParams* params, long* id);   // 0x00C12CD0\n')
t=sub(t,'(CSample*)request->m_pBank->m_samples.Find(&request->m_key)','request->m_pBank->m_bufferedSamples.FindByKey(request->m_key)')
t=sub(t,'            SSampleFormat format;\n            if (header.GetFormat(&format, request->m_size) >= 0) {','            CAudioFormat format;\n            if (header.GetFormat(reinterpret_cast<SAudioFormatDesc*>(&format), reinterpret_cast<void*>(request->m_size)) >= 0) {')
t=sub(t,'CreateSample(&format,','CreateBufferedSample(&format,')
t=sub(t,'CSoundDriver* driver = (CSoundDriver*)request->m_pBank->m_drivers.Find(&sample);','CDriver* driver = request->m_pBank->m_drivers.FindByKey(sample);')
t=sub(t,'header.FillPlayParameters(&params)','header.FillPlayParameters(params)'); t=sub(t,'CreateDriver(sample, &params)','CreateDriver(sample, params)')
t=sub(t,'m_pOwner->StartSound(driver, 0, &request->m_24, &request->m_08)','m_pOwner->StartEvent(driver, 0, &request->m_params, &request->m_08)')
t=sub(t,'    long              m_24;                                 // +0x24\n    unsigned char     _pad28[0x74 - 0x28];\n','    CPKVoiceParams    m_params;                             // +0x24\n')
t=sub(t,'    long              m_key;                                // +0x1c','    unsigned long     m_key;                                // +0x1c')
t=t.replace('CreateSample 0x00C0E7E0','CreateBufferedSample 0x00C0E7E0').replace('StartSound 0x00C12CD0','StartEvent 0x00C12CD0')
W(p,t)
ed('00c4b270',('    virtual void v00();                                 // slot 0: 0x00C4AB90','    virtual void OnReadComplete(bool success, unsigned char* pRequestId);   // slot 0: 0x00C4AB90'))
ed('00c4b300',('    virtual void v00();                     // slot 0: 0x00C4AB90','    virtual void OnReadComplete(bool success, unsigned char* pRequestId);   // slot 0: 0x00C4AB90'))
p=P('00c4b270'); t=R(p); assert t.count('SStreamSegment')==2; W(p,t.replace('SStreamSegment','PKCBufferedReaderParams'))
p=P('00c267e0'); t=R(p); W(p,sub(t,'struct CSoundEventManager;\n\nclass CPooledResource','struct CSoundEventManager;\nstruct CSoundEvent;\n\nclass CPooledResource'))
# the Ogg stream: the shared classes of libpk/IAudioStream.h
_DF='#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23\n#include "libpk/IAudioStream.h"\n\n'
p=P('00c885c0'); t=R(p); i=t.index('struct OggVorbis_File {'); j=t.index('\nCOggVorbisStream::~COggVorbisStream()')+1
W(p,t[:i]+_DF+'extern "C" int __fastcall ov_clear(OggVorbis_File* vf) throw(...);    // 0x00C8A7E0\n\n'+t[j:])
p=P('00c88780'); t=R(p); i=t.index('// ---- libogg 1.1'); j=t.index('COggVorbisStream::COggVorbisStream(void* source'); j=t.index('\nCOggVorbisStream::COggVorbisStream(void* source')+1
t=t[:i]+_DF+'''// libpk's vorbisfile. throw(...): a function with C linkage counts as one that does not throw under /EHsc.
extern "C" int __fastcall ov_open_callbacks(void* datasource, OggVorbis_File* vf, char* initial, long ibytes) throw(...);   // 0x00C8CAE0
extern "C" long __fastcall ov_seekable(OggVorbis_File* vf) throw(...);                      // 0x00C8A950
extern "C" vorbis_comment* __fastcall ov_comment(OggVorbis_File* vf, int link) throw(...);  // 0x00C8BAE0
extern "C" vorbis_info* __fastcall ov_info(OggVorbis_File* vf, int link) throw(...);        // 0x00C8BAB0

'''+t[j:]
t=sub(t,'    if (ov_open(&m_reader','    if (ov_open_callbacks(&m_reader'); t=sub(t,"libpk's vorbisfile ov_open 0x00C8CAE0","libpk's vorbisfile ov_open_callbacks 0x00C8CAE0")
i=t.index('// Shape: the vorbisfile entry points are'); j=t.index('`vc` / `vi` are named'); t=t[:i]+'// Shape: the vorbisfile entry points have C linkage and are declared throw(...): without it /EHsc takes them for functions\n//   that do not throw and drops the state-1 store before ov_open_callbacks. '+t[j:]
W(p,t)
p=P('00c88870'); t=R(p); i=t.index('// Shape:'); h=t[:i]
W(p,h+'''// Shape: a thin row of the constructor 0x00C88780, which stores the class table 0x012BF1C4: its object holds this function.
// Flags: /EHsc
#include "../src/compiled/00/c8/COggVorbisStream_COggVorbisStream_00c88780.cpp"
''')
p=P('00c312c0'); t=R(p); i=t.index('\n')+1; W(p,t[:i]+'// Leaf: ?CreateEntry@CWaveEntryMap@@QAEPAUSWaveEntry@@PBQAX@Z\n'+t[i:])
