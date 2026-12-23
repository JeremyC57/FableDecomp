# tick_edits.py TREE: the edits of kit GEN_TICK_1 in a side tree that holds HEAD's files (after the CODA kit) of the six rows and the two headers
import sys,glob,re
T=sys.argv[1]+'/rebuild/'
def f(a): return glob.glob(T+'src/compiled/*/*/*_%s.cpp'%a)[0]
def w(a,s): open(f(a),'w').write(s)
H='#define FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE\n#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33\n'
LK='extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14\n'
w('00c1c110','''// CAudioResources::Tick() -- EH-framed: under the lock 0x0143BAFC one CODA_Process; then, under the module's lock 0x0143BB14, the playbacks of the event manager and the timed update of the sound system
// Leaf: ?Tick@CAudioResources@@UAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1C110, 129 bytes. No call reaches it; it is the only slot of the class table 0x012B3290.
// Name: descriptive (libpk has no PDB or RTTI). The landed class table of CAudioResources (libpk/CAudioResources.h, rows 0x00C1C230 and 0x00C1C700) calls slot 0
//   Tick: the 50 Hz timer of CSoundEventManager has the audio resources as its target. Was ?Shutdown@CAIStateGroup_JackOfBladesBase_00c1c110@@QAEXXZ.
// Callees: CODA_Process 0x00C336A0 (it cannot throw, so the first lock has no EH state), CSoundEventManager::UpdatePlaybacks 0x00C11F50, CSoundSystem::TimerUpdate 0x00C092D0.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_UPDATEPLAYBACKS
'''+H+'''#include "libpk/CSoundSystem.h"
#include "libpk/CAudioResources.h"
#define FABLE_RETAIL_CODA_API
#include "engine/CodaPositionApi.h"   // the CODA C API
'''+LK+'''extern PKCCriticalSection g_soundLock;            // 0x0143BAFC

void CAudioResources::Tick()
{
    {
        PKCProtectionInstance processLock(&g_soundLock);
        CODA_Process();
    }
    PKCProtectionInstance lock(&g_lock_0143bb14);
    PManager->UpdatePlaybacks();
    PManager->Owner->TimerUpdate();
}
''')
w('00c092d0','''// CSoundSystem::TimerUpdate() -- EH-framed: under the module's lock the music player is updated; when the system is driven by the timer and the next update is due, CSoundSystem::Update runs and the time of the next one is set, 1000 / rate ms from now
// Leaf: ?TimerUpdate@CSoundSystem@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C092D0, 175 bytes. Its one caller is CAudioResources::Tick 0x00C1C110, which passes the owner of the event manager.
// Name: descriptive (libpk has no PDB or RTTI). The class is the one of the landed Process 0x00C09270, which runs the same Update 0x00C091F0 when +0x74 is zero.
//   Was ?Close@CPixelShader_00c092d0@@QAEXXZ.
// Callees: CSoundPlayer::Update 0x00C15C70, GetTickCount (IAT 0x0143FDFC), CSoundSystem::Update 0x00C091F0, __ftol2.
// Shape: the save of edi is sunk into the armed path; the pool constant is -1000.0f.
'''+H+'''#include "libpk/CSoundSystem.h"
'''+LK+'''extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();   // IAT 0x0143FDFC

void CSoundSystem::TimerUpdate()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    if (Player)
        Player->Update();
    if (!TimerDriven)
        return;
    unsigned long now = GetTickCount();
    if (now > NextUpdate) {
        Update();
        NextUpdate = now - (long)(-1000.0f / UpdateRate);
    }
}
''')
w('00c15c70','''// CSoundPlayer::Update() -- EH-framed: under the module's lock, the update of the player's instance manager (+0x08)
// Leaf: ?Update@CSoundPlayer@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C15C70, 90 bytes. Its one caller is CSoundSystem::TimerUpdate 0x00C092D0, which passes the player at +0x60.
// Name: descriptive (libpk has no PDB or RTTI). The landed members of the class (Stop 0x00C15CD0 and its neighbours) use the same instance manager at +0x08.
//   Was ?Update@CTCInventoryMagic_00c15c70@@QAEXXZ.
// Callees: CInstanceManager::Update 0x00C2D490.
'''+H+'''#include "libpk/CSoundSystem.h"
'''+LK+'''struct CInstanceManager { void Update(); };       // 0x00C2D490

void CSoundPlayer::Update()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    Instances->Update();
}
''')
for a,o,n in (('01212460','_unattributed::unattributed_Shutdown00c1c110_00c1c110','CAudioResources::Tick'),('01210b6c','_unattributed::unattributed_Close00c092d0_00c092d0','CSoundSystem::TimerUpdate'),('01211c18','_unattributed::unattributed_Update00c15c70_00c15c70','CSoundPlayer::Update')):
    s=open(f(a)).read(); assert s.count(o)==1; w(a,s.replace(o,n))
