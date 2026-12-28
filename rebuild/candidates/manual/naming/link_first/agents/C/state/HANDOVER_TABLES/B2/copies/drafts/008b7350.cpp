// CCreatureAction_FodderPrimaryAttack::Initialise() -- a wasp attacking a live flagged wasp uses WASP_VS_WASP, anything else STRIKE_MEDIUM_FRONT; then the base Initialise
// Leaf: ?Initialise@CCreatureAction_FodderPrimaryAttack@@UAEXXZ
// Grade: RELOCATION_MATCH -- retry wave 2 (sec4): the +0x91 dead test through CThing::IsDead() const (Ego_r.pdb
//   ?IsDead@CThing@@QBE_NXZ, a bool accessor) instead of a direct bit test; the bool accessor keeps retail's register
//   choice / test-and-branch shape.
//   before the GetPItem object call (retail calls GetPItem first); named def-class locals fix the order but add a
//   `mov ecx,eax` (282v278). Needs the GetSubDef body in sight (else frame 0x10 vs 4).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B7350, 278 bytes (288 with padding), virtual Initialise.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const
//   CCreatureDef>*) 0x00485815 (on the thing's def at +0x70), CCharString(const char*, long) 0x0099EBF0 ("WASP_VS_WASP"
//   0x0127A590 / "STRIKE_MEDIUM_FRONT" 0x012778B0), CCombatActionBase::SetCombatAnimation 0x008574D0, ~CCharString
//   0x0099EAE0, CCombatActionBase::Initialise 0x00857520.
// Layout: PCreature +0x08 and the combat target pointer +0xa8 (retail CCreatureActionBase is 0xa8 bytes); CThing +0x6c
//   flag bit 3, +0x70 the thing's def, +0x91 dead bit; CCreatureDef CreatureGroup +0xac (0x100 = wasp, by these
//   strings); the def's RefCount +0x04, Destroy in vtable slot 1.
// Shape: two CDefPointer locals (the creature's at function scope, the target's in the if block, sharing its frame
//   word with the animation string); the inner choice is one SetCombatAnimation on a ternary of two CCharString
//   if/else implicit conversions merged by VC (`push -1` hoisted above the branch); the def releases are the CDefPointer destructors (the null tests
//   fold away after the dereference).
#include "fable_compiler.h"
// GetSubDef<CCreatureDef> is the shared template of engine/CDefinitionManager.h in its size body (0x00485815), not a stand-in.
// Inline-budget: the noinline in those shared GetSubDef bodies -- retail calls 0x00485815 out of line; the body in sight tells VC7.1 that the out pointer does not escape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY      // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
class CThing { public:
    unsigned char _pad00[0x6c];
    unsigned char m_flags6c;                          // +0x6c bit 3
    unsigned char _pad6d[3];
    CDefClassBase* m_pDef;                            // +0x70
    unsigned char _pad74[0x91 - 0x74];
    unsigned char m_flags91;                          // +0x91 bit 0: dead
    bool IsDead() const { return (m_flags91 & 1) != 0; }   // Ego_r.pdb ?IsDead@CThing@@QBE_NXZ
};
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (p.GetPItem() != 0) {
        if (!((CThing*)p.GetPItem())->IsDead())
            return true;
    }
    return false;
}
class CCombatActionBase { public:                            // retail sizeof 0x114
    virtual void v00();
    unsigned char _pad04[4];
    CBaseIntelligentPointer PCreature;                // +0x08
    unsigned char _pad10[0xa8 - 0x10];
    CBaseIntelligentPointer PTarget;                  // +0xa8
    unsigned char _padb0[0x114 - 0xb0];
    void SetCombatAnimation(const CCharString& name); // 0x008574D0 (Ego_r.pdb ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z)
    virtual void Initialise();                                // 0x00857520
};
class CCreatureAction_FodderPrimaryAttack : public CCombatActionBase { public:
    void Initialise();
};

void CCreatureAction_FodderPrimaryAttack::Initialise()
{
    CDefPointer<const CCreatureDef> creatureDef;
    CThing* creature = (CThing*)PCreature.GetPItem();
    creature->m_pDef->GetSubDef(&creatureDef);
    if (creatureDef->CreatureGroup == 0x100 && IS_THING_ALIVE(PTarget) && (((CThing*)PTarget.GetPItem())->m_flags6c & 8)) {
        CDefPointer<const CCreatureDef> targetDef;
        CThing* target = (CThing*)PTarget.GetPItem();
        target->m_pDef->GetSubDef(&targetDef);
        if (targetDef->CreatureGroup == 0x100)
            SetCombatAnimation("WASP_VS_WASP");
        else
            SetCombatAnimation("STRIKE_MEDIUM_FRONT");
    } else
        SetCombatAnimation("STRIKE_MEDIUM_FRONT");
    CCombatActionBase::Initialise();
}