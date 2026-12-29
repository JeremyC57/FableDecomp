// CSoundEventGroup::Initialise(CHost* host, void* owner, long param) -- remember the owner at +4, register with the host's observable at +0x104 (virtual slot 9 with `this`), then update (0x00C29EC0 with the parameter)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C29F70, length 48 bytes.
// Callees: virtual slot 9 (+0x24) of the object at host+0x104 (this listener by address), the update @ 0x00C29EC0 (on `this`; labelled "CEngineInternalPrimitiveParticleSpriteTrailGroup::AddMember",
// propagated). Shape: the owner stored before the virtual call, `this` in esi, `ret 0Ch`. The chunk label "CGameScriptInterface::GetWaterHeightAtPosition" is propagated; named by address.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c29f70 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Initialise@CSoundEventGroup@@QAEXPAUCSoundEventManager@@JPAUCSoundEvent@@@Z
// Flags: /O2 /Oy /W3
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

void CSoundEventGroup::Initialise(CSoundEventManager* manager,long id,CSoundEvent* first)
{
    Index=id;
    manager->m_events.ActiveGroups.Add(this);
    AddMember(first);
}
