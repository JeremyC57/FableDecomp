"""d4.py: rows whose own CString goes, the owner rows, the map's Insert, the buffered reader"""
import re,glob
L='SCRATCH/lanes/CD2/'
B={}
def src(r,d='st0'): return open(L+'n3/src0/%s.cpp'%r).read()
TRIO='#define FABLE_RETAIL_CSTRING_BUILDERS\n#define FABLE_RETAIL_CSTRING_ALLOCCOPY\n#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR\n#include "engine/CString.h"\n'
def cs(t,sink=None):
    """own CString / CDebugBreak / sink out, engine/CString.h in"""
    n=0
    for p in (r'\nclass CString \{.*?\n\};[^\n]*',r'\nstruct CDebugBreak \{.*?\n\};[^\n]*',r'\nextern char\* _afxPchNil;[^\n]*',r'\ntypedef void \(__fastcall\* PFN\w+\)\(const char\* \w+\);',r'\nextern PFN\w+ g_pfnAssertHook;[^\n]*'):
        t,k=re.subn(p,'',t,count=1,flags=re.S); assert k==1,p; n+=k
    return t
for r in ('00c312c0','00c35510','00c355e0','00c1ac40'):
    t=cs(src(r)); i=re.search(r'^(?:#include|#define|extern|void|unsigned|struct|class|template)',t,re.M).start(); t=t[:i]+TRIO+t[i:]
    t=t.replace('CString line(_afxPchNil);','CString line;').replace('line.m_pBuffer','line.m_pchData'); t=re.sub(r'\n{3,}','\n\n',t); B[r]=t
t=src('00c4b300'); t=cs(t); i=t.index('struct SReadRequest'); j=t.index('class PKCReadSource')
t=t[:i]+t[j:]
t=t.replace('#include "libpk/PKCProtectionInstance.h"\n#include "libpk/PKCSemaphore.h"\n','#define FABLE_RETAIL_PKCMAILBOX_BUFFEREDREADER_PASS23\n#define FABLE_RETAIL_CSEGMENTFILE_PASS23\n#include "libpk/PKCMailbox.h"\n#include "libpk/PKCStaticQueue.h"\n#include "libpk/PKCBufferedReaderParams.h"\n'+TRIO)
t=t.replace('const PKCBufferedReaderParams& segment','const PKCBufferedReaderParams& params').replace('segment.m_granularity','params.Granularity').replace('segment.m_lookAhead','params.BaseBuffers').replace('segment.m_lookBehind','params.ExtraBuffers')
a='PKCStaticQueue<SReadRequest> m_requests;   // +0x34'; assert t.count(a)==1; t=t.replace(a,'PKCStaticQueue<unsigned long> m_requests;   // +0x34: the request ids')   # as C_NSOUND_2 has it
B['00c4b300']=re.sub(r'\n{3,}','\n\n',t)
t=src('00c4b270')
for a,b in (('PKCStaticQueue<SReadRequest>(count)','PKCStaticQueue<unsigned long>(count)'),('struct SReadRequest { unsigned long m_id; };            // one word: the request id (the landed 0x00C4BB00)\n\n',''),('PKCStaticQueue<SReadRequest> m_requests;            // +0x34;','PKCStaticQueue<unsigned long> m_requests;           // +0x34: the request ids;')): assert t.count(a)==1,a; t=t.replace(a,b)
B['00c4b270']=t.replace('const PKCBufferedReaderParams& segment','const PKCBufferedReaderParams& params')
t=src('00c094a0')
for a,b in [('SetRolloffCurve(float step);                // 0x00C1BD80','SetRolloffCurve(float curve);               // 0x00C1BD80'),('SetDefaultRange(float rangeMin, float rangeMax);               // 0x00C1B9A0','SetDefaultRange(float minimum, float maximum);   // 0x00C1B9A0'),
 ('extern bool g_SoundSystemActive;                                  // 0x0143BAF8','extern bool g_SoundSystemActive;                                 // 0x0143BAF8'),
 ('LimitA(record->LimitA), LimitB(record->LimitB), P78(0)','UpdateRate(record->GameTurnFreq), TimerDriven(record->InternalProcess), NextUpdate(0)'),
 ('SetSteeringWorld(record->World)','SetSteeringWorld(record->DebugInterface)'),('record->TimeStep','record->RolloffCurve'),('record->RangeMin, record->RangeMax','record->DefaultMinDist, record->DefaultMaxDist'),
 ('record->A4, record->A0, record->A8','record->VirtualPlayers, record->PhysicalPlayers, record->HeapSize'),
 ('#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33\n#include "libpk/CSoundSystemOwner.h"\n','#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33\n#define FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE\n#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS\n#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CTOR\n#include "libpk/CForwardingAudioFile.h"\n#include "libpk/PKCDefaultFileManager.h"\n#include "libpk/CSoundSystemOwner.h"\n')]:
    assert t.count(a)==1,a; t=t.replace(a,b)
B['00c094a0']=t
t=src('00c09380')
for a,b in [('    FrameUpdate();\n    WaitForSprite();','    StopMusic();\n    WaitForMusic();'),('#include "libpk/CSoundSystemOwner.h"\n','#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23           // the class of the file manager\n#include "libpk/PKCFileManager.h"\n#include "libpk/CSoundSystemOwner.h"\n')]: assert t.count(a)==1,a; t=t.replace(a,b)
B['00c09380']=t
t=src('00c12300'); i=t.index('class PKCCriticalSection;'); t=t[:i]+t[t.index('#include "libpk/PKCProtectionInstance.h"',i):]; t=t.replace('lock((PKCCriticalSection*)&g_soundSystemLock)','lock(&g_soundSystemLock)')
i=t.index('struct CSoundEvent {'); j=t.index('};\n',i)+3; t=t[:i]+'''#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_STATE_OWNER_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_EVENT_PASSES
#include "libpk/CSoundEventGroup.h"
'''+t[j:]; B['00c12300']=t
t=src('00c10dd0'); i=t.index('#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE'); B['00c10dd0']=t[:i]+'''#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundSystemOwner.h"
#include "engine/LHA_CAtmosSystem.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void __stdcall SetRolloffCurve(float curve);        // 0x00C1BD80

int CSoundEventManager::SetRolloffCurve(float curve)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    ::SetRolloffCurve(curve);
    Member7c8 |= 6;                                 // the gain and the roll-off have changed
    if (Owner->Atmos)
        Owner->Atmos->UpdateMaps();
    return 0;
}
'''
HEAD=lambda r: open(glob.glob(L+'tree/rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r))[0]).read()
t=HEAD('00c1a510')
for a,b in [('PKCTRRedblackMap_00c1b720','PKCTRRedblackMap'),('PKCTRRedblackNode_00c1b720','PKCTRRedblackMapNode'),('PKCTRAllocator_00c1b720','CMapNodeAllocator')]: t=t.replace(a,b)
for a,b in [('virtual void* Alloc(); ','virtual void* Allocate(); '),('PAllocator->Alloc()','PAllocator->Allocate()'),('// Same-TU body of the landed Insert 0x00C1B720 (context only, landed separately).\n','// Insert 0x00C1B720 has its one body here; its row includes this file.\n'),('(the landed body, same TU)','(its body is in this file)'),("Insert's landed body in the TU","Insert's body in this file")]:
    assert t.count(a)==1,a; t=t.replace(a,b)
B['00c1a510']=t
t=HEAD('00c1b720'); i=t.index('struct PKCTRRedblackNode_00c1b720 {')
t=t[:i].replace('PKCTRRedblackMap_00c1b720','PKCTRRedblackMap').replace('PKCTRRedblackNode_00c1b720','PKCTRRedblackMapNode').replace('// Leaf: Insert\n','// Leaf: ?Insert@PKCTRRedblackMap@@QAEJPBKPBQAX@Z\n// Flags: /EHsc\n')
B['00c1b720']=t+"""// Unit: a thin row of PKCDefaultFileManager::OpenFile 0x00C1A510. That function gets the bytes of Fable.exe only when the compiler sees this body, so the
//   body stands there once and this row includes the file.
#include "../src/compiled/00/c1/PKCDefaultFileManager_OpenFile_00c1a510.cpp"
"""
if __name__=='__main__':
    for r,b in B.items(): open(L+'n3/v/%s.cpp'%r,'w').write(b)
    print(*B)
