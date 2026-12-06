// COpinionReactionManagerDef::operator=(const COpinionReactionManagerDef&) -- the compiler-generated member-wise def assignment: the parent def base (out-of-line CDefClassBase part, name, sub-def map), the blur vector, eight reaction maps, the match list, the frequency-traits block and its two cursors; returns *this
// Leaf: ??4COpinionReactionManagerDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067CE50, length 240 bytes (`ret 4`, returns `this`).
// Identity: the body is reached through the `jmp` thunk COpinionReactionManagerDef::Copy 0x0067CE40 (slot 19 of vtable 0x0125B7DC,
//   rtti-vtables.tsv); ??4COpinionReactionManagerDef@@QAEAAV0@ABV0@@Z in the Ego_r + FableWin name sets.
// Callees: CDefClassBase::operator= 0x00431F10, the SubDefInfoMap vector operator= 0x00431F90, vector<CBlurredAttitudesDef>::operator=
//   0x0067D450, the trees' operator= 0x0067D030 (AttitudeCondition), 0x0067D190 (TargetingCondition), 0x0067D2F0 (PreReactionDelay),
//   0x004E99AE (ToleranceToBeingHit), 0x0045DD2C (the four bool maps), list<CReactionMatch*>::operator= 0x0067CF40.
// Layout: engine/COpinionReactionManagerDef.h (FABLE_RETAIL_OPINION_STRENGTH_PASS26 over CParentDefClassBase.h; retail offsets asserted
//   there: Matches +0xA8, FrequencyTraits +0x324); the frequency-traits block is the 0x278-byte POD CReactionFrequencyTraitsArray
//   (`rep movsd`, 0x9E dwords).
// Shape: the compiler-generated assignment (the shared header declares no operator=, as in the 0x004F914A CHeroExperienceDef and
//   0x00631720 CUIDef precedents): CParentDefClassBase's implicit assignment expands (FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN), each map's
//   implicit operator= is the tree's out-of-line operator=, the vectors' / list's operator= are STLport's out-of-class bodies declared
//   only (FABLE_RETAIL_STLP_VECTOR_ASSIGN, FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL).
// PRIORITY def25 (DEF25, BRIEF_DEF25 scope 1, rm): was a row-local model (made-up CReactionMatchList, CBlurredAttitudesDefVector and
//   CRetailTree_0067d0f0 / _0067d250 / _0067d3b0 binders of 0x0067CF40, 0x0067D450, 0x0067D030, 0x0067D190, 0x0067D2F0); now the
//   shared headers, so every call emits the callee's STLport spelling.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_COPINIONREACTIONMANAGERDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#include "engine/CBlurredAttitudesDef.h"
#include "engine/COpinionReactionManagerDef.h"

namespace {
// Fidelity: scaffolding, not retail: the shared header declares no operator=, so the assignment is the compiler-generated one; this
// TU emits its out-of-line COMDAT through this use. Retail's caller is COpinionReactionManagerDef::Copy 0x0067CE40 (its own row).
void AssignOpinionReactionManagerDef(COpinionReactionManagerDef& def, const COpinionReactionManagerDef& other)
{ def = other; }
}
