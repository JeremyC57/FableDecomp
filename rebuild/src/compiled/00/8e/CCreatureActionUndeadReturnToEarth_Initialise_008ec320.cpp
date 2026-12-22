// CCreatureAction_UndeadReturnToEarth::Initialise() -- the undead sinks back into the ground: spawn the creature definition's "SINK" special effect at its position (when its special-effects sub-def maps that name), suspend its animation, then the combat-action Initialise
// Leaf: ?Initialise@CCreatureAction_UndeadReturnToEarth@@UAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EC320, length 208 bytes (plain `ret`, virtual).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (PCreature +8, three times), CDefClassBase::GetSubDef<
// CSpecialEffectsDef>(CDefPointer<const CSpecialEffectsDef>&) 0x00669580 on the thing's definition (+0x70), CCharString(const char*,
// long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CSpecialEffectsDef::GetEffectFromString(const CCharString&, long&) 0x00669D30,
// CThing::GetPos 0x004C73D0, __fastcall CreateEffectThing(long, const C3DVector*, bool)
// 0x006E0880, CThingAICreature::SetSuspendAnimation(bool, long) 0x00833A10, CCombatActionBase::Initialise 0x00857520 (direct
// base call, after the effect).
// Shape: the TeleportIn/TeleportOut lookup (0x008B9F20) without the CreateEffects gate: the creature's def is a
// named local, both lookups stand in one `&&`, and the sub-def pointer (ebp) is released at the very end; the implicitly converted
// string temporary keeps its construction flag in ebx (zeroed at entry) and the condition stands in a frame byte. The suspend call goes through a second named creature local so GetPItem runs before the
// two constant arguments are pushed.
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

class CThingAICreature { public:
public:
    void SuspendAI(bool, void*);   // 0x00833A10
};

class CThing : public CThingAICreature { public:
    unsigned char  _pad0[0x70];
    CDefClassBase* m_pDef;                      // +0x70
    const C3DVector& GetPos() const;       // 0x004C73D0
};

class CTCDParticleEmitter { public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
};

class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};

class CCombatActionBase { public:
    virtual void v00();
    virtual void Initialise();                  // 0x00857520
    unsigned char           _pad04[4];
    CIntelligentPointer<CThing> PCreature;          // +0x08
    unsigned char           _pad10[0x114 - 0x10];
};

class CCreatureAction_UndeadReturnToEarth : public CCombatActionBase { public:
    virtual void Initialise();
};

void CCreatureAction_UndeadReturnToEarth::Initialise()
{
    CDefPointer<const CSpecialEffectsDef> effectsSlot;
    long effectType = 0;
    CDefClassBase* def = PCreature.GetPItem()->m_pDef;
    if (def->GetSubDef(&effectsSlot) && effectsSlot->GetEffectFromString("SINK", effectType))
        CTCDParticleEmitter::Create(effectType, *(&PCreature.GetPItem()->GetPos()), false);
    CThing* sinking = PCreature.GetPItem();
    sinking->SuspendAI(true, 0);
    CCombatActionBase::Initialise();
}
