// Leaf: ?PlayEvent@CSoundEventManager@@UAEHABVCET@LHA@@ABVCEventPlayOptions@3@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C133D0, 159 bytes. Under the lock 0x0143BB14: the entry of the event key from the owner's map, -1 without one,
//   else the entry's sound list is played with the options (0x00C13310).
// Name: slot 16 of the class table 0x012B2748. LHA::CEngine::PlayEvent(const LHA::CET&, const LHA::CEventPlayOptions&) has that slot in the type records of
//   Ego_r.pdb and FableWin.pdb. The class name is descriptive (libpk has no PDB), as in the neighbours 0x00C12D50 (slot 15) and 0x00C12E50 (slot 14).
// Descriptive: libpk manager and event types follow the list, voice and driver operations.
#define FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"
#include "libpk/CCustomDriver.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCProtectionInstance.h"
#include <string.h>
extern PKCCriticalSection g_soundSystemLock;
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,ActiveGroups)==0xd8);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Groups)==0x318);
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_nextId)==0x88c);

int CSoundEventManager::PlayEvent(const LHA::CET& event,const LHA::CEventPlayOptions& options)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CNamedEntry* source = Owner->EventMap->Find(event);
    if (!source)
        return -1;
    return PlaySoundList(source,options);
}
