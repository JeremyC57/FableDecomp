"""edit.py: the headers and sources of EVENT_UPDATE_1 (run in the worktree, on HEAD's text)"""
import os, struct
R = lambda p: open(p, encoding='utf-8', newline='').read()
def W(p, t): open(p, 'w', encoding='utf-8', newline='').write(t)
def ed(p, prs):
    t = R(p); crlf = '\r\n' in t; t = t.replace('\r\n', '\n')
    for a, b in prs: assert t.count(a) == 1, (p, t.count(a), a[:80]); t = t.replace(a, b)
    W(p, t.replace('\n', '\r\n') if crlf else t)
H, C = 'rebuild/include/libpk/', 'rebuild/src/compiled/00/'
ed(H + 'CFader.h', [('SetFadeOutTime 0x00C25E50, SetMaxRate 0x00C25E80,', 'SetFadeOutTime 0x00C25E50, SetTailWaitTime 0x00C25E80,'),
 ('    float        m_maxRate;                     // +0x40\n', '    float        m_tailWaitTime;                // +0x40 how long the output has to stay silent before the tail is over (SetReverbTailWaitTimeMS)\n'),
 ('#ifdef FABLE_RETAIL_CFADER_CTOR_DTOR\n', '''#ifdef FABLE_RETAIL_CFADER_STEPS
    // Opt-in (EVENT_UPDATE_1, 2026-12-23): the steps of the sound-event manager's reverb fader. Descriptive names (libpk has no PDB or RTTI; this is
    // not the script class CFader of the PDBs), after the LHA::CEngine slots that set the times. Declarations only.
    void SetFadeInTime(float time);             // 0x00C25E20
    void SetFadeOutTime(float time);            // 0x00C25E50
    void SetTailWaitTime(float time);           // 0x00C25E80
    void Update();                              // 0x00C25F40
    bool IsTailOver();                          // 0x00C25DE0
    void FadeIn();                              // 0x00C25E00
#endif
#ifdef FABLE_RETAIL_CFADER_CTOR_DTOR
''')])
ed(H + 'CAudioResources.h', [('struct CSoundEventManager;\n', '''struct CSoundEventManager;
#ifdef FABLE_RETAIL_CAUDIORESOURCES_SETREVERBPARAMETERS
namespace LHA { class CReverbParameters; }
#endif
'''), ('#ifdef FABLE_RETAIL_CAUDIORESOURCES_SETHEADROOMBITS\n', '''#ifdef FABLE_RETAIL_CAUDIORESOURCES_SETREVERBPARAMETERS
    void SetReverbParameters(const LHA::CReverbParameters& parameters);   // 00C1C210
#endif
#ifdef FABLE_RETAIL_CAUDIORESOURCES_SETHEADROOMBITS
''')])
ed(H + 'CSoundEventManager.h', [('#include "engine/LHA_CEngine.h"\n#include "engine/LHA_CEventPlayOptions.h"\n', '''#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
#define FABLE_RETAIL_LHA_CENGINE_INTERFACE
#define FABLE_RETAIL_CFADER_STEPS
#include "libpk/CFader.h"
#endif
#include "engine/LHA_CEngine.h"
#include "engine/LHA_CEventPlayOptions.h"
'''),
 (''' unsigned char FaderStorage[0x50];                       // +0x7D8 the fader (libpk/CFader.h)
 bool ReverbParametersChanged;                           // +0x828 (SetReverbParameters)
 long ReverbParameters[21];                              // +0x82C (SetReverbParameters copies 84 bytes)
''', '''#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
 // Opt-in (EVENT_UPDATE_1, 2026-12-23): the reverb members with their types, and the reverb step of Update 0x00C12880. Descriptive names.
 CFader m_fader;                                         // +0x7D8
 bool ReverbParametersChanged;                           // +0x828 (SetReverbParameters)
 LHA::CReverbParameters ReverbParameters;                // +0x82C
 void UpdateReverb();                                    // 0x00C12040
 void UpdatePlaybackReverbLevels();                      // 0x00C12000
#else
 unsigned char FaderStorage[0x50];                       // +0x7D8 the fader (libpk/CFader.h)
 bool ReverbParametersChanged;                           // +0x828 (SetReverbParameters)
 long ReverbParameters[21];                              // +0x82C (SetReverbParameters copies 84 bytes)
#endif
'''),
 ('FABLE_STATIC_ASSERT_AT(68, offsetof(CSoundEventManager,FaderStorage)==0x7d8);\n', '''#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
FABLE_STATIC_ASSERT_AT(68, offsetof(CSoundEventManager,m_fader)==0x7d8);
#else
FABLE_STATIC_ASSERT_AT(68, offsetof(CSoundEventManager,FaderStorage)==0x7d8);
#endif
'''),
 (' void AssignPendingItems();                                           // 0x00C10CD0\n#endif\n', ''' void AssignPendingItems();                                           // 0x00C10CD0
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
 void UpdatePlaybackReverbLevels();                                   // 0x00C12000 (EVENT_UPDATE_1; descriptive, declaration only)
#endif
''')])
DESC = 'Descriptive name (libpk has no PDB or RTTI; three PDBs searched, type records included); basis in rebuild/oracles/descriptive_names.tsv.'
FN = '// CFader here is the libpk fader of libpk/CFader.h, not the script class of that name in the PDBs.\n'
def row(p, t): assert os.path.exists(C + p), p; W(C + p, t)
row('c2/CTCOnHeroPush_IsAngry_00c25de0.cpp', '''// CFader::IsTailOver() -- true once the output has been silent for the tail wait time
// Leaf: ?IsTailOver@CFader@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25DE0, 22 bytes. One caller, 0x00C12040, on the sound-event manager's reverb fader.
// Evidence: +0x3C is the time CFader::Update 0x00C25F40 adds up while the output is zero; +0x40 is what CSoundEventManager::SetReverbTailWaitTimeMS
//   0x00C11710 (LHA::CEngine slot 32) stores. The former name CTCOnHeroPush::IsAngry was a propagated label.
// ''' + DESC + '\n' + FN + '''#define FABLE_RETAIL_CFADER_STEPS
#include "libpk/CFader.h"

bool CFader::IsTailOver()
{
    return m_silentTime >= m_tailWaitTime;
}
''')
row('c2/CBankFileAsyncData_FreeBuffer_00c25e00.cpp', '''// CFader::FadeIn() -- starts to fade in, unless the fader does so already or is at its full level
// Leaf: ?FadeIn@CFader@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25E00, 21 bytes. One reference, the tail jump of 0x00C12040, on the manager's reverb fader.
// Evidence: state 1 is the one in which CFader::Update 0x00C25F40 raises the level by the fade-in step, 3 is full; the twin 0x00C25EA0 starts the fade out.
//   The former name FreeBuffer(CBankFileAsyncData*) belongs to 0x009D5410.
// ''' + DESC + '\n' + FN + '''#define FABLE_RETAIL_CFADER_STEPS
#include "libpk/CFader.h"

void CFader::FadeIn()
{
    if (m_state != 3 && m_state != 1)
        m_state = 1;
}
''')
row('c2/CFader_SetMaxRate_00c25e80.cpp', '''// CFader::SetTailWaitTime(float time) -- sets how long the output has to stay silent before the tail is over (+0x40)
// Leaf: ?SetTailWaitTime@CFader@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25E80, 10 bytes: mov eax,[esp+4] ; mov [ecx+40h],eax ; ret 4
// Evidence: CSoundEventManager::SetReverbTailWaitTimeMS 0x00C11710 (LHA::CEngine slot 32 in Ego_r and FableWin) hands its argument to it, and IsTailOver
//   0x00C25DE0 compares the value with the silent time. The constructor 0x00C26010 sets 250. The former name SetMaxRate had no such basis.
// ''' + DESC + '\n' + FN + '''#define FABLE_RETAIL_CFADER_STEPS
#include "libpk/CFader.h"

void CFader::SetTailWaitTime(float time)
{
    m_tailWaitTime = time;
}
''')
p = C + 'c2/CFader_CFader_00c26010.cpp'; t = R(p); a, b = t.index('struct CRampedParam {'), t.index('#pragma auto_inline(off)')
t = t[:a] + '''#define FABLE_RETAIL_CRAMPEDPARAM_DEFAULT_CTOR
#define FABLE_RETAIL_CFADER_STEPS
#define FABLE_RETAIL_CFADER_CTOR_DTOR
#define FABLE_RETAIL_CFADER_SETVALUE_DECL
#include "libpk/CFader.h"

''' + t[b:]; W(p, t)
ed(p, [('give the max rate and both', 'give the tail wait time and both'), ('//   SetMaxRate @ 0x00C25E80 (landed as "AddExclusiveObserver"),', '//   SetTailWaitTime @ 0x00C25E80,'), ('void CFader::SetMaxRate(float rate)\n{\n    m_maxRate = rate;', 'void CFader::SetTailWaitTime(float time)\n{\n    m_tailWaitTime = time;'), ('    SetMaxRate(250.0f);', '    SetTailWaitTime(250.0f);')])
for a, o, n, m, fn in (('00c11710', 'AddObserver_00c25e80', 'SetTailWaitTime', 'SetReverbTailWaitTimeMS', '0x00C25E80'), ('00c11780', 'AddObserver', 'SetFadeInTime', 'SetReverbFadeUpTimeMS', '0x00C25E20'), ('00c117f0', 'AddObserver_00c25e50', 'SetFadeOutTime', 'SetReverbFadeDownTimeMS', '0x00C25E50')):
    p = C + 'c1/unattributed_AddConstraintRepeat%s_%s.cpp' % (a, a); t = R(p); assert '\r' not in t
    i = t.index('#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE'); head = t[:i].split('\n')
    keep = [l for l in head if l.startswith(('// Leaf:', '// Flags:', '// Name (naming', '//   that Ego_r', '//   The class is', '// Descriptive:', '// Vendor naming V2', '// Retail: Fable.exe'))]
    keep = [l.split(' Only the row')[0] for l in keep]
    W(p, '\n'.join(['// CSoundEventManager::%s(float) -- under the module lock 0x0143BB14, hands the time to the reverb fader at +0x7D8 (CFader::%s %s)' % (m, n, fn)] + keep) + '''
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;   // 0x0143BB14

void CSoundEventManager::%s(float timeMS)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    m_fader.%s(timeMS);
}
''' % (m, n))
row('c1/CVBordelloScript_HeroWorksInBrothel_00c12040.cpp', '''// CSoundEventManager::UpdateReverb() -- ticks the reverb fader and passes its level to the playbacks; new parameters go to the audio resources only once
//   the old reverb's tail is over, and then the fader fades in again
// Leaf: ?UpdateReverb@CSoundEventManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C12040, 82 bytes. One caller, CSoundEventManager::Update 0x00C12880 (0x00C12901).
// Evidence: `this` is the manager of 0x00C12880; +0x7D8 is its fader, and SetReverbParameters 0x00C11860 (LHA::CEngine slot 35) fills +0x82C, sets +0x828
//   and starts the fade out. The former name CV_BordelloScript::HeroWorksInBrothel was a propagated label.
// ''' + DESC + '''
// Shape: `&m_fader` is held in edi for all three fader calls, `this` in esi; the last statement is a tail jump.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
#define FABLE_RETAIL_CAUDIORESOURCES_SETREVERBPARAMETERS
#include "libpk/CSoundEventManager.h"
#include "libpk/CAudioResources.h"

void CSoundEventManager::UpdateReverb()
{
    m_fader.Update();
    UpdatePlaybackReverbLevels();
    if (ReverbParametersChanged && m_fader.IsTailOver()) {
        Resources->SetReverbParameters(ReverbParameters);
        ReverbParametersChanged = false;
        m_fader.FadeIn();
    }
}
''')
ed(C + 'c1/CSoundEventManager_Update_00c12880.cpp', [('    void Rebuild();                        // 0x00C12040', '    void UpdateReverb();                   // 0x00C12040'), ('    Rebuild();\n', '    UpdateReverb();\n')])
row('c1/E2_E2_00c1c210.cpp', '''// CAudioResources::SetReverbParameters(const LHA::CReverbParameters&) -- does nothing in the release build
// Leaf: ?SetReverbParameters@CAudioResources@@QAEXABVCReverbParameters@LHA@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1C210, 3 bytes: ret 4
// Evidence: two callers, both with the audio resources as `this`: CSoundEventManager::UpdateReverb 0x00C12040 passes the manager's reverb parameters (+0x82C),
//   CAudioResources::Init 0x00C1C220 passes the default block 0x012B3238.
// ''' + DESC + '''
#define FABLE_RETAIL_CAUDIORESOURCES_SETREVERBPARAMETERS
#include "libpk/CAudioResources.h"

void CAudioResources::SetReverbParameters(const LHA::CReverbParameters&)
{
}
''')
E = open(os.environ['FABLE_EXE'], 'rb').read(); pe = struct.unpack_from('<I', E, 60)[0]; so = pe + 24 + struct.unpack_from('<H', E, pe + 20)[0]
def rd(va, k):
    for i in range(struct.unpack_from('<H', E, pe + 6)[0]):
        vs, a, rs, rp = struct.unpack_from('<4I', E, so + 40 * i + 8)
        if a <= va - 0x400000 < a + rs: return E[rp + va - 0x400000 - a:][:k]
def lit(b):
    v = struct.unpack('<f', b)[0]
    for d in range(1, 10):
        s = '%.*g' % (d, v)
        if struct.pack('<f', float(s)) == b: break
    else: raise SystemExit('no literal')
    if 'e' in s: s = '%.1f' % v; assert struct.pack('<f', float(s)) == b
    return (s if '.' in s else s + '.0') + 'f'
f = [lit(rd(0x12b3238 + 4 * i, 4)) for i in range(21)]
row('c1/unattributed_CallWith00c1c220_00c1c220.cpp', '''// CAudioResources::Init() -- sets the default reverb parameters
// Leaf: ?Init@CAudioResources@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1C220, 11 bytes: push 0x012B3238 ; call 0x00C1C210 ; ret
// Name: the one libpk/CAudioResources.h declares and the constructor 0x00C1C700 calls (descriptive, libpk has no PDB or RTTI).
// 0x012B3238: 84 bytes in .rdata in front of the class table 0x012B3290, one LHA::CReverbParameters (float Parameters[21] in FableWin and Ego_r). HEAD had
//   the address as a plain number.
#define FABLE_RETAIL_LHA_CENGINE_INTERFACE
#define FABLE_RETAIL_CAUDIORESOURCES_SETREVERBPARAMETERS
#include "engine/LHA_CEngine.h"
#include "libpk/CAudioResources.h"

static const LHA::CReverbParameters DefaultReverbParameters = { {        // 0x012B3238
''' + ''.join('    %s,\n' % ', '.join(f[i:i + 7]) for i in range(0, 21, 7)) + '''} };

void CAudioResources::Init()
{
    SetReverbParameters(DefaultReverbParameters);
}
''')
ed(H + 'CCodaPlayback.h', [('#ifdef FABLE_RETAIL_CCODAPLAYBACK_GETSTATUS\n', '''#ifdef FABLE_RETAIL_CCODAPLAYBACK_UPDATEREVERBLEVEL
    void UpdateReverbLevel(struct CSoundEventManager* manager);            // 0x00C27540 (EVENT_UPDATE_1; descriptive, declaration only)
#endif
#ifdef FABLE_RETAIL_CCODAPLAYBACK_GETSTATUS
''')])
row('c1/CEntryOwner00c12000_ApplyEntries_00c12000.cpp', '''// CSoundEventManager::UpdatePlaybackReverbLevels() -- calls UpdateReverbLevel for every playback of the pool that has an event
// Leaf: ?UpdatePlaybackReverbLevels@CSoundEventManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C12000, 61 bytes. One caller, CSoundEventManager::UpdateReverb 0x00C12040.
// Evidence: +0x224 is the CCodaPlayback pool of the manager's event set (count +0x228, accessor 0x00C13700, element +4 the event), the one
//   CSoundEventManager::UpdatePlaybacks 0x00C11F50 goes over; the call for each playback, 0x00C27540, reads the reverb fader's output.
// ''' + DESC + '''
// Shape: the pool's address is formed once outside the loop and its count is read again in each pass.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_CCODAPLAYBACK_UPDATEREVERBLEVEL
#include "libpk/CSoundEventManager.h"
#include "libpk/CCodaPlayback.h"

void CSoundEventManager::UpdatePlaybackReverbLevels()
{
    for (unsigned long i = 0; i < m_events.Playbacks.m_count; ++i) {
        CCodaPlayback* playback = m_events.Playbacks.Get(i);
        if (playback->PEvent)
            playback->UpdateReverbLevel(this);
    }
}
''')
import glob
q = glob.glob(C + 'c2/*_00c27540.cpp'); assert len(q) == 1
W(q[0], '''// CCodaPlayback::UpdateReverbLevel(CSoundEventManager* manager) -- jumps to the function that reads the manager's reverb fader
// Leaf: ?UpdateReverbLevel@CCodaPlayback@@QAEXPAUCSoundEventManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27540, 5 bytes: jmp 0x00C271E0. One caller, CSoundEventManager::UpdatePlaybackReverbLevels 0x00C12000, for
//   each element of the CCodaPlayback pool, with the manager as the argument.
// Same class: CPhysicalPlayer, the landed class name of 0x00C271E0 and 0x00C271F0, and CCodaPlayback are one class (class table 0x012B4034); a later
//   kit merges the two names. The cast below is only between the two names.
// ''' + DESC + '''
#define FABLE_RETAIL_CCODAPLAYBACK_UPDATEREVERBLEVEL
#include "libpk/CCodaPlayback.h"
struct CSoundEventManager;
struct CPhysicalPlayer {
    void UpdateManagerTime(CSoundEventManager* manager);   // 0x00C271E0
};

void CCodaPlayback::UpdateReverbLevel(CSoundEventManager* manager)
{
    reinterpret_cast<CPhysicalPlayer*>(this)->UpdateManagerTime(manager);
}
''')
