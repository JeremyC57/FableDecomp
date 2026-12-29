// CSoundEventManager::EventSet3DPos(unsigned int event, const LHA::CVector& position) -- under the module lock, the position of an event
// Descriptive libpk names; native slot27 and position-field behavior, no original PDB coverage.
// Flags: /EHsc
// Leaf: ?EventSet3DPos@CSoundEventManager@@UAEXIABVCVector@LHA@@@Z
// Naming (kit C_PKTABLES_2, 2026-12-25): the event is `struct CSoundEvent` in the callees, as in the landed list functions PKCTRList<CSoundEvent> (was `class`).
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?SetEventPosition@CSoundEventManager@@UAEXJABVC3DVector@@@Z. It is slot 27 of the table 0x012B2748, and the
//   slot has this name and these parameters in the class record of LHA::CEngine in both PDBs (libpk/CSoundEventManager.h).
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_ENGINE_SLOT_NAMES
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "engine/LHA_CEventPlayOptions.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundPosition.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;
void CSoundEventManager::EventSet3DPos(unsigned int key,const LHA::CVector& position)
{
 PKCProtectionInstance lock(&g_soundSystemLock);
 CSoundEvent* const& event=m_events.FindInChildThenSelf(key);
 if(event){
  CSoundPosition data;
  data.Relative=event->GetPositionFlag(this);
  data.Position=reinterpret_cast<const C3DVector&>(position);     // the three words are copied as they are; both classes are three floats
  event->Set3DPosition(this,data);
 }
}
