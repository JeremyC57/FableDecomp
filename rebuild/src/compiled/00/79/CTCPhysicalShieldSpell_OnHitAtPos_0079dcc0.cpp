// CTCPhysicalShieldSpell::OnHitAtPos(const C3DVector& position) -- a hit on the shield spawns one of the two PHYSICAL_HIT special effects (a coin toss on the world's random seed) at the hit position, when the shield def's special-effects sub-def maps that name
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079DCC0, 178 bytes (`ret 4`; PDB ?OnHitAtPos@CTCPhysicalShieldSpell@@UAEXABVC3DVector@@@Z).
// Callees: CCharString() @ 0x0099E4B0, CTCBase::GetWorld() @ 0x00686A70, CWorld::GetWorldSeed() @ 0x0049D810, GFFloatRandom
//   @ 0x004978A0 (`__fastcall`, the float on the stack, the seed in ecx), CCharString::operator=(const char*) @ 0x0099EFE0
//   ("PHYSICAL_HIT1" @ 0x0126C524 / "PHYSICAL_HIT2" @ 0x0126C514), CDefClassBase::GetSubDef<CSpecialEffectsDef> @ 0x00669580,
//   CSpecialEffectsDef::GetEffectFromString @ 0x00669D30, CTCSpecialAbilities::CreateParticleEffect(long, const C3DVector&)
//   @ 0x0072AB70 (static `__fastcall`, PDB SIPAVCThing@@JABVC3DVector@@@Z), ~CCharString @ 0x0099EAE0. 0.5f @ 0x0122F59C.
// Shape: if/else of the two operator= calls tail-merges into `push A / jmp / push B / call`; both lookups stand in one `&&` and the
//   counted def pointer is released by its destructor at the end, as in the landed 0x008EC320.
// Name fix (agentNF5 2026-11-10): CWorld 0x0049D810 is ?GetWorldSeed@CWorld@@QBEPAKXZ (Ego_r.pdb / FableWin.pdb; engine/CWorld.h), was GetPRandomSeed.
// Leaf: ?OnHitAtPos@CTCPhysicalShieldSpell@@UAEXABVC3DVector@@@Z
#include "fable_compiler.h"
#include "engine/C3DVector.h"

// The def classes come from the shared headers: the call at 0x00669580 is CDefClassBase::GetSubDef<CSpecialEffectsDef> (Ego_r.pdb, FableWin.pdb)
// with its shared body kept out of line; CSpecialEffectsDef::GetEffectFromString 0x00669D30 is declared only: this row emits no copy of it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"

class CThing;
class CWorld { public:
    unsigned long* GetWorldSeed() const;                    // 0x0049D810
};
float __fastcall GFFloatRandom(float range, unsigned long* seed);   // 0x004978A0
class CSpecialAbilitiesPhysicalShieldDef : public CDefClassBase { public: };
class CTCSpecialAbilities { public:
    static CThing* __fastcall CreateParticleEffect(long type, const C3DVector& position);   // 0x0072AB70
};
class CTCBase { public:
    virtual void v00();
    CThing* ParentThing;                                // +0x04
    bool    ToBeRemoved;                                // +0x08
    bool    IsInGlobalUpdateTCs;                        // +0x09
    unsigned char _pad0a[2];
protected:
    CWorld& GetWorld() const;   // 0x00686A70
};
class CTCPhysicalShieldSpell : public CTCBase { public:
    CSpecialAbilitiesPhysicalShieldDef* PDef;           // +0x0c CDefPointer<const CSpecialAbilitiesPhysicalShieldDef>::Object
    virtual void OnHitAtPos(const C3DVector& position);
};

void CTCPhysicalShieldSpell::OnHitAtPos(const C3DVector& position)
{
    CCharString effectName;
    if (GFFloatRandom(1.0f, GetWorld().GetWorldSeed()) < 0.5f)
        effectName = "PHYSICAL_HIT1";
    else
        effectName = "PHYSICAL_HIT2";
    CDefPointer<const CSpecialEffectsDef> effects;
    long effectType = 0;
    if (PDef->GetSubDef(&effects) && effects->GetEffectFromString(effectName, effectType))
        CTCSpecialAbilities::CreateParticleEffect(effectType, position);
}
