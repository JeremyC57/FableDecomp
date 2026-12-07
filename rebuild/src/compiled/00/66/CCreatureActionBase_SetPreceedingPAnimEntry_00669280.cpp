// CCreatureActionBase::SetPPreceedingAnimationEntry(CCountedPointer<CAnimationEntry>& entry) -- hand the action the animation entry of the action it takes over from (counted-pointer assignment into PPreceedingPAnimEntry at +0x7C)
// Leaf: ?SetPPreceedingAnimationEntry@CCreatureActionBase@@QAEXAAV?$CCountedPointer@VCAnimationEntry@@@@@Z
// Retail: Fable.exe @ 0x00669280, 83 bytes, `ret 4`; one caller 0x00664577 in CThingCreatureBase::SetCurrentAction (0x006644F0), which
//   passes the old action's PAnimEntry +0x74. Byte family: 0x00669280 / 0x00992470 / 0x009FD870 differ only in the member offset.
// Port + respell (agent BEH35, 2026-12-07): was the descriptive ?SetPreceedingPAnimEntry@CCreatureActionBase@@QAEXABV?$CCountedPointer@VCAnimationEntry@@@@@Z
//   on a row-local padded class. The name is Ego_r.pdb 0x00545550 + FableWin.pdb 0x01D941B0
//   ?SetPPreceedingAnimationEntry@CCreatureActionBase@@QAEXAAV?$CCountedPointer@VCAnimationEntry@@@@@Z (by non-const reference); its Ego_r
//   neighbours ?SetKiller@CThingDeadCreature@@ 0x00545500 and ??0CEventDied@NEntityEvents@@ 0x005455B0 sit in the same order as retail
//   0x00669230 / 0x00669280 / 0x00669300 (the CThingCreatureBase TU's out-of-line inline copies). Class model: engine/CCreatureActionBase.h
//   retail branch (FULL_MEMBERS: PAnimEntry +0x74, PPreceedingPAnimEntry +0x7C) with the add-only _SETCURRENTACTION opt-in.
// Body: PPreceedingPAnimEntry = entry -- the inline CCountedPointer::operator= / ShareData (engine/CCountedPointer.h).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETCURRENTACTION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CCreatureActionBase.h"

void CCreatureActionBase::SetPPreceedingAnimationEntry(CCountedPointer<CAnimationEntry>& entry)
{
    PPreceedingPAnimEntry = entry;
}
