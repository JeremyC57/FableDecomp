// NAnimationEvents::CManager::GetEmbeddedEvents(long animation, void* names) -- fetch the animation's counted stats (bank at +4: 0x00A242C0 then C3DAnimationInfo::GetAnimationStats @ 0x00A269C0) and have them fill the embedded event names (0x00A50BF0), releasing the stats (count block decremented, object destroyed and block freed at zero)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F91E0, length 84 bytes.
// Callees: 0x00A242C0 (the bank's animation lookup, `ret 4`), 0x00A269C0 (the stats counted pointer by hidden pointer), 0x00A50BF0 (on the stats with the out pointer; the manifest labels "GetAbilityLevel" / "CGraphicDataBank::ChangeScene" are propagated), operator delete @ 0x00BFE9BC. Shape: the hidden result pointer pushed before the inner call's argument, the inlined release, `ret 8`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006f91e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetEmbeddedEvents@CManager@NAnimationEvents@@ABEXKAAV?$vector@U?$pair@VCCharString@@M@std@@V?$allocator@U?$pair@VCCharString@@M@std@@@2@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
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

void NAnimationEvents::CManager::GetEmbeddedEvents(unsigned long anim, std::vector<std::pair<CCharString,float> >& events) const
{
    CCountedPointer<const C3DAnimationStats> stats = MeshDataBank->PeekAnimation(anim)->GetAnimationStats();
    stats->GetAllEvents(events);
}
