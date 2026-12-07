// CSpecialEffectsDef::Transfer(CPersistContext& context) -- the slot-18 override of CDefClassBase::Transfer: persists the special-effects
//   name map SpecialEffectsMap (+0x28) through CPersistContext::Transfer<CSpecialEffectsStringMap> (out of line)
// Leaf: ?Transfer@CSpecialEffectsDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045C8C3, 16 bytes, thiscall, `ret 4`; slot 18 of ??_7CSpecialEffectsDef@@6B@ (0x0123300C).
// Name (DEF49, R48-2 / NAME_FIXES def48): Ego_r.pdb + FableWin.pdb ?Transfer@CSpecialEffectsDef@@UAEXAAVCPersistContext@@@Z. Was the
//   made-up ?Transfer@S@@QAEXPAVCPersistContext@@@Z on a row-local struct S calling the made-up ?Xfer@CPersistContext@@QAEXPAX@Z.
// Callee: CPersistContext::Transfer<CSpecialEffectsStringMap> 0x0045C8D3
//   (??$Transfer@VCSpecialEffectsStringMap@@@CPersistContext@@QAEXAAVCSpecialEffectsStringMap@@@Z, landed; declared, not defined here).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_COPY
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#include "fable_compiler.h"
#include "stlport/fable_map.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CPersistContext.h"
#pragma optimize("s", on)   // the def module is size-optimised

void CSpecialEffectsDef::Transfer(CPersistContext& context)
{
    context.Transfer(SpecialEffectsMap);
}
