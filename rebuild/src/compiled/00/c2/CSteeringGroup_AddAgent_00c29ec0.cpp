// CSoundEventGroup::AddMember(CSteeringAgent* agent) -- link an agent in at the head of the group's member list: the agent's group word (+0x30) = this, its next word (+0x34) = the old head (+0x08), the head = the agent
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C29EC0, 19 bytes, __thiscall, `ret 4`:
//   mov eax,[esp+4] ; mov [eax+30h],ecx ; mov edx,[ecx+8] ; mov [eax+34h],edx ; mov [ecx+8],eax ; ret 4
// Naming (sweep1, 2026-10-25): was landed as CEngineInternalPrimitive::Update (a propagated manifest label);
//   descriptive (no PDB covers this library). FINDINGS chunk 436: it is the inverse of the landed
//   CSoundEventGroup::RemoveAgent 0x00C29EE0, maintaining the same list (head +0x08 of the group, vtable 0x012B40A4, linked
//   through the agent's +0x34, the agent's group word +0x30); callers 0x00C13285 and 0x00C29F91.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c29ec0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?AddMember@CSoundEventGroup@@QAEXPAUCSoundEvent@@@Z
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

void CSoundEventGroup::AddMember(CSoundEvent* event)
{
    event->Group=this;
    event->Next=First;
    First=event;
}
