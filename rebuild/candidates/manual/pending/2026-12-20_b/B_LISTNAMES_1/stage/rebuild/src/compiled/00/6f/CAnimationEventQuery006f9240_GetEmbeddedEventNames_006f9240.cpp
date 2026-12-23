// NAnimationEvents::CManager::GetEmbeddedEventNames(unsigned long anim, vector<CCharString>& names) const -- the names of all timing events of the animation's stats
// Leaf: ?GetEmbeddedEventNames@CManager@NAnimationEvents@@ABEXKAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F9240, 84 bytes, `ret 8`.
// Callees: CMeshDataBank::PeekAnimation 0x00A242C0, C3DAnimationInfo::GetAnimationStats 0x00A269C0, C3DAnimationStats::GetAllEventNames 0x00A4EF90.
// Name: Ego_r.pdb and FableWin.pdb (private). The twin GetEmbeddedEvents 0x006F91E0 has the same form.
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_EVENT_NAMES
#define FABLE_RETAIL_C3DANIMATIONSTATS_GETALLEVENTNAMES
#define FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CManager.h"
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/C3DAnimationStats.h"
#include "engine/CMeshDataBank.h"

void NAnimationEvents::CManager::GetEmbeddedEventNames(unsigned long anim, std::vector<CCharString>& names) const
{
    CCountedPointer<const C3DAnimationStats> stats = MeshDataBank->PeekAnimation(anim)->GetAnimationStats();
    stats->GetAllEventNames(names);
}
