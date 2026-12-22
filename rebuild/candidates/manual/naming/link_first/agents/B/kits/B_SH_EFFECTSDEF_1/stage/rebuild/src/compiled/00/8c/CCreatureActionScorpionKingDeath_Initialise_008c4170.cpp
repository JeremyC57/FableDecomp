// CCreatureAction_ScorpionKingDeath::Initialise() -- animation FALL_TO_DEATH, base Initialise, then look the "DEATH" effect up in the owner's CSpecialEffectsDef and create that effect thing at the owner's position
// Leaf: ?Initialise@CCreatureAction_ScorpionKingDeath@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C4170, length 218 bytes (+ int3 padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCombatActionBase::SetCombatAnimation @ 0x008574D0,
// CCharString::~CCharString @ 0x0099EAE0, CCombatActionBase::Initialise @ 0x00857520,
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CDefClassBase::GetSubDef<CSpecialEffectsDef> @ 0x00669580,
// CSpecialEffectsDef::GetEffectFromString(const CCharString&, long&) @ 0x00669D30 (on the special-effects def),
// CThing::GetPos @ 0x004C73D0, Create(long defIndex, const C3DVector&, long) @ 0x006E0880 (__fastcall).
// Shape: the owner's def (+0x70 of the thing behind the CIntelligentPointer at +8) is copied into a by-value holder
// (null-tested add-ref, null-tested release through slot 1) only around the GetSubDef call; the out CDefPointer and
// the looked-up index are zeroed in the frame first; the sub-def is copied out of the out slot into a holder kept in
// esi (its null test merges with the `if`, its release is the trailing `dec [esi+4] ; jne`), so the dead out slot is
// reused by the block-scoped "DEATH" string; the bool result survives the string's destructor in bl. Create's third
// argument (0) is pushed before the owner's position is fetched.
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

class CBaseObject;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

class CThing { public:
    unsigned char  _pad00[0x70];
    CDefPointer<const CDefClassBase> PDef;   // +0x70
    CDefPointer<const CDefClassBase> GetDef() const { return PDef; }
    const C3DVector& GetPos() const;              // 0x004C73D0
};

class CTCDParticleEmitter { public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
};

class CCombatActionBase { public:                             // retail sizeof 0x114
    virtual void v00();
    long                    _pad04;
    CBaseIntelligentPointer POwner;                    // +0x08
    unsigned char           _body[0x114 - 0x10];
    void SetCombatAnimation(const CCharString& name);    // 0x008574D0
    virtual void Initialise();                                 // 0x00857520
    CThing* GetOwner() const { return (CThing*)POwner.GetPItem(); }
};

class CCreatureAction_ScorpionKingDeath : public CCombatActionBase { public:
    void Initialise();
};

void CCreatureAction_ScorpionKingDeath::Initialise()
{
    SetCombatAnimation("FALL_TO_DEATH");
    CCombatActionBase::Initialise();
    CDefPointer<const CSpecialEffectsDef> out;
    long effectIndex = 0;
    GetOwner()->GetDef()->GetSubDef(&out);
    const CSpecialEffectsDef* effects = out.Get();
    if (effects) {
        bool found;
        {
            CCharString name("DEATH", -1);
            found = effects->GetEffectFromString(name, effectIndex);
        }
        if (found)
            CTCDParticleEmitter::Create(effectIndex, GetOwner()->GetPos(), 0);
    }
}
