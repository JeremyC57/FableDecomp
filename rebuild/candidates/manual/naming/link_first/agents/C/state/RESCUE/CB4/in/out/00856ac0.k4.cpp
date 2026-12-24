// CCombatActionBase::SetupCombatAnimation() -- let the creature pick an entry from CombatAnimations and play it from -1 to 1
// Naming wave 28 (family d4): 0x00666B50 is ?GetAppropriateCombatAnimationFromList@CThingCreatureBase@@QBEJABV?$vector@PBVCAnimationEntry@@..@Z
//   (Ego_r.pdb / FableWin.pdb const member, DECISIONS_W27 D4) over the STLport vector<const CAnimationEntry*>. Was CThingCreatureBase_Calls::..(const CAnimationEntryVector&) (QAE).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00856AC0, length 52 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature at +8), CThingCreatureBase::
// GetAppropriateCombatAnimationFromList(const std::vector<const CAnimationEntry*>&) @ 0x00666B50 (returns the
// index), CCreatureActionBase::SetAnimation(CAnimationEntry*, float, float) @ 0x00693030 (-1.0f, 1.0f).
// CombatAnimations is the vector whose first-pointer sits at +0xf0 (Ego_r.pdb name; +0x104 in the PDB build;
// retail's CCombatActionBase is 0x114 bytes, modelled locally).
// Shape: the vector address is pushed (edi) before the creature is fetched, the index call's result indexes
// the vector's first pointer (`mov ecx,[edi] ; mov edx,[ecx+eax*4]`), then the two float immediates and the
// entry are pushed right to left.

class CAnimationEntry;

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETANIMATION
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCombatActionBase.h"

class CThingCreatureBase { public:                    // engine/CThingCreatureBase.h is a data layout without members: only this call is used
    long GetAppropriateCombatAnimationFromList(const std::vector<const CAnimationEntry*>& animations) const;   // 0x00666B50
};


class CCombatActionBase : public CCreatureActionBase { public:
    unsigned char _pad04[4];                    // +0x04
    CIntelligentPointer<CThingCreatureBase> PCreature;               // +0x08
    unsigned char _pad10[0xf0 - 0x10];          // +0x10
    std::vector<const CAnimationEntry*> CombatAnimations;   // +0xf0
    unsigned char _padfc[0x114 - 0xfc];         // +0xfc
    void SetupCombatAnimation();
};

void CCombatActionBase::SetupCombatAnimation()
{
    SetAnimation(*CombatAnimations[PCreature.GetPItem()->GetAppropriateCombatAnimationFromList(CombatAnimations)], -1.0f, 1.0f);
}