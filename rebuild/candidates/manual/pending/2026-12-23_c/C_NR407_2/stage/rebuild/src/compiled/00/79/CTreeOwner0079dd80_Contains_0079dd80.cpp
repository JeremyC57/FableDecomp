// CTCPhysicalShieldSpell::GetAllowReactionsOnHit(CThing* thing) -- true when the attacker is in the set AllowReactionAttackers
// Leaf: ?GetAllowReactionsOnHit@CTCPhysicalShieldSpell@@QAE_NPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079DD80, length 48 bytes.
// Identity: Ego_r.pdb / FableWin.pdb declare it in CTCPhysicalShieldSpell; the tree is AllowReactionAttackers (+0x48), which the landed
//   AllowReactionsOnHitFromAttacker 0x0079E580 fills. Was the stand-in ?Contains@CTreeOwner_0079dd80@@QAEJJ@Z.
// Callee: the tree's const member-template find 0x0079F210 (hidden iterator result, key by reference), through std::set::find.
// Shape: the tree is addressed once (`lea esi,[ecx+48h]`) for the find and the read of its header node; the result is `xor eax,eax ; cmp ; setne al`.
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE   // the tree's const member-template find 0x0079F210, declared only
#define FABLE_RETAIL_STLP_SET_FIND_TEMPLATE    // std::set::find over it
#define FABLE_RETAIL_STLP_SET                  // std::set::end
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_BRIAR_ROSE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCPhysicalShieldSpell.h"

bool CTCPhysicalShieldSpell::GetAllowReactionsOnHit(CThing* thing)
{
    std::set<CThing*>::iterator it = AllowReactionAttackers.find(thing);
    return it != AllowReactionAttackers.end();
}
