// CSoundResource::~CSoundResource() -- drop an event that has played out, stop one that still plays, then leave the registry's list of sounds
// Leaf: ??1CSoundResource@@QAE@XZ
// Names: descriptive (libpk has no PDB or RTTI). The class is CSoundResource, the item of the resource registry's sound list (libpk/CAmbientSoundList.h): registry +0,
//   playing event +4 (-1: none), number +8, peak +0xc, reference count +0x10.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37930, 53 bytes (+ int3 padding), __fastcall, plain `ret`.
// Callers: the deleting destructor 0x00C2AAB0 and CResourceRegistry::ReleaseSound 0x00C2A600. The manifest's "Fastcall_PlayerModeDeactivate" is propagated.
// Callees: DropFinishedVoice 0x00C377F0 (`this` still in ecx), GetEventManager 0x00C377E0, CSoundEventManager::EventStop (slot 22, +0x58) and Remove of the
//   list of the sounds (slot 8, +0x20, registry +0x38).
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDRESOURCE_MEMBERS
#include "libpk/CSoundEventManager.h"
#include "libpk/CResourceRegistry.h"

CSoundResource::~CSoundResource()
{
    DropFinishedVoice();
    long voice = m_voice;
    if (voice != -1) {
        GetEventManager()->EventStop(voice);
        m_voice = -1;
    }
    m_pRegistry->m_sounds.Remove(this);
}
