// COpinionReactionManager::GetAttitudeType(const CThing& thing, const CTCOpinionSource* source) const -- with an opinion source, the attitude found by the shared attitude/reaction lookup under the attitude mask; without one, the thing's attitude to the player
// Leaf: ?GetAttitudeType@COpinionReactionManager@@QBE?AW4EOpinionAttitudeType@@ABVCThing@@PBVCTCOpinionSource@@@Z
// (Ego_r.pdb / FableWin.pdb, public const. engine/COpinionReactionManager.h defines the body inline in the class
// (FABLE_RETAIL_CTCWIFE_MARRY); retail inlines it in its callers and keeps this out-of-line COMDAT copy. NF551 moved the row off
// its row-local class model (AttitudeMask +0x554, the header's retail offset) onto the header in the row-carried pick-any form
// (NF535-1 / NF543-3): a TU-local user compiled with inline_depth(0) emits the header's body, EQ at 0x00681500.)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00681500, length 44 bytes (`ret 8`). Callees:
// COpinionReactionManager::GetAttitudeOrReactionType @ 0x00701010 (thing, true, mask, source),
// COpinionReactionManager::GetThingAttitudeToPlayer @ 0x00701840 (thing).
// Shape: the source is tested first; the found arm pushes source, the mask address (`lea eax,[ecx+554h]`), the `true`
// immediate and the thing right to left; each arm ends in its own `ret 8`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWIFE_MARRY
#include "fable_compiler.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/COpinionReactionManager.h"

namespace {
#pragma inline_depth(0)
EOpinionAttitudeType UseGetAttitudeType(const COpinionReactionManager& manager, const CThing& thing, const CTCOpinionSource* source)
{
    return manager.GetAttitudeType(thing, source);
}
#pragma inline_depth()
}
