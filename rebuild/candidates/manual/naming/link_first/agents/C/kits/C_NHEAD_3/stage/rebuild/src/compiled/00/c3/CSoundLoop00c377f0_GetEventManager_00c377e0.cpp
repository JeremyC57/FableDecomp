// CSoundResource::GetEventManager() -- the event manager of the sound system that the registry belongs to
// Leaf: ?GetEventManager@CSoundResource@@QAEPAUCSoundEventManager@@XZ
// Names: descriptive (libpk has no PDB or RTTI). The class is CSoundResource, the item of the resource registry's sound list (libpk/CAmbientSoundList.h): registry +0,
//   playing event +4 (-1: none), number +8, peak +0xc, reference count +0x10.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C377E0, 11 bytes, thiscall, plain `ret`.
// Callers: DropFinishedVoice 0x00C377F0, Update 0x00C37840 and the destructor 0x00C37930. The catalog label "CPlayer::GetCurrentMode" is propagated.
// Shape: registry +0 -> atmosphere system +4 -> sound system +0x38, three dependent loads.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#define FABLE_RETAIL_CSOUNDSYSTEM_ATMOS_CLASS
#define FABLE_RETAIL_CSOUNDRESOURCE_MEMBERS
#include "libpk/CSoundSystem.h"
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"

CSoundEventManager* CSoundResource::GetEventManager()
{
    return m_pRegistry->m_pSystem->m_pSoundSystem->EventManager;
}
