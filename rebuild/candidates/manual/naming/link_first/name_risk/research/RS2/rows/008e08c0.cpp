// NCreatureMode::CModeCreatureIsProjectile::Recover() -- the thrown creature lands: resume its animation and physics if it was in state 1, make it play the knockdown-recover combat action, then remove this projectile mode (0x39)
// Leaf: ?Recover@CModeCreatureIsProjectile@NCreatureMode@@AAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E08C0, 203 bytes (`ret`).
// Callees: CThingAICreature::SuspendAI(bool, long) 0x00833A10; the creature's physics object (+0x60) virtual slots 40
// (+0xa0, enable) and 44 (+0xb0, wake); CCombatAction_GenericStrikeResponseKnockdownRecoverBase(CThingCreatureBase*, bool)
// 0x00867AF0 (then the derived CCombatAction_GenericStrikeResponseKnockdownRecover vtable 0x0127191C from its inline ctor);
// Name fix (agentNF7 2026-11-10): SetCurrentAction 0x006644F0 takes const CCreatureActionBase& (Ego_r.pdb); the local CCombatActionBase stand-in (no base) replaced by the shared engine/CCombatActionBase.h, so the temporary's dtor binds ??1CCombatActionBase@@UAE@XZ 0x0062E900.
class CCreatureActionBase;
// CThingCreatureBase::SetCurrentAction(const CCreatureActionBase&) 0x006644F0; ~CCombatActionBase 0x0062E900;
// CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (inlined GetInterface, CTCCreatureModeManager = type 0x31,
// bit 17 of +0x24); CTCCreatureModeManager::RemoveMode(unsigned long) 0x0073ABA0.
// Layout (PDB CModeCreatureIsProjectile 0x88, matches retail): CModeStandBase 0x68, StartThrow +0x68, Filter +0x74,
// OldTargetFlags +0x80, PCreature +0x84. Creature: state byte +0x10, physics object +0x60. The recover action is a 0x118-byte
// frame temporary (retail CCombatActionBase is 0x114 bytes; CanBeHit/Flip follow).
// Shape: the action is an unnamed temporary passed by reference (built, used, destroyed by the implicit derived dtor = the
// out-of-line base dtor); VC duplicates the RemoveMode tail for the GetInterface miss arm.
#define FABLE_RETAIL_CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS  // NF264 (q12750): CCombatActionBase::AllowsCombinationAnims override, so emitted tables bind slot 66 = 0x0062EA10 as retail
#include "fable_compiler.h"
class CCreatureActionBase;
class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CPhysicsObject {
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void SetEnabled(bool enabled);   // slot 40 (+0xa0)
    virtual void v041(); virtual void v042(); virtual void v043();
    virtual void Wake();   // slot 44 (+0xb0)
};

class CCombatActionBase;

class CThingAICreature { public:
    void SuspendAI(bool suspend, void* suspender);   // 0x00833A10 (Ego_r.pdb CThingAICreature::SuspendAI)
};
struct CThingAnimatable {                  // empty here: only its member is called (thing base at offset 0)
};

class CThingCreatureBase : public CThingAnimatable { public:
    unsigned char   _pad00[0x10];
    unsigned char   m_state;               // +0x10 creature state byte (compared with 1)
    unsigned char   _pad11[0x0f];
    unsigned long   m_presentBits[9];      // +0x20 std::bitset of interface types
    CInterfaceMap   m_interfaces;          // +0x44
    unsigned char   _pad54[0xc];
    CPhysicsObject* PPhysics;              // +0x60
    bool SetCurrentAction(const CCreatureActionBase& action);   // 0x006644F0
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CTCCreatureModeManager { public:            // interface type 0x31
    void RemoveMode(unsigned long mode);   // 0x0073ABA0
};

#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"   // ~CCombatActionBase 0x0062E900 (virtual), base CCreatureActionBase (Ego_r.pdb)
class CCombatAction_GenericStrikeResponseKnockdownRecoverBase : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void FinishAction();
    virtual void FrameUpdate();
    virtual long GetAnimationTransitionInTime() const;
    virtual bool IsActionReadyForInterruption() const;
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsOverrideableByActionOfSamePriority() const;
    virtual void OnAnimationLoaded();
 public:   // vtable 0x01271BAC
    bool CanBeHit;                         // +0x114
    bool Flip;                             // +0x115
    CCombatAction_GenericStrikeResponseKnockdownRecoverBase(CThingCreatureBase& owner, bool flip);   // 0x00867AF0 (Ego_r + FableWin AAV)
};

class CCombatAction_GenericStrikeResponseKnockdownRecover : public CCombatAction_GenericStrikeResponseKnockdownRecoverBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x0127191C
    CCombatAction_GenericStrikeResponseKnockdownRecover(CThingCreatureBase* owner, bool flip)
        : CCombatAction_GenericStrikeResponseKnockdownRecoverBase(*owner, flip)
    {
    }
};

#include "engine/C3DVector.h"

class CAnimFilterOfGroup { public:                // vtable 0x01267568
    virtual void v00();
    void*         Group;                   // +4 (CCharString)
    unsigned long GroupCRC;                // +8
};

struct CModeStandBase {                    // retail sizeof 0x68
    virtual void v00();
    unsigned char _body[0x64];
};

namespace NCreatureMode {

struct CModeCreatureIsProjectile : CModeStandBase {
    C3DVector           StartThrow;        // +0x68
    CAnimFilterOfGroup  Filter;            // +0x74
    unsigned long       OldTargetFlags;    // +0x80
    CThingCreatureBase* PCreature;         // +0x84
    private:
    void Recover();
    public:
};

void CModeCreatureIsProjectile::Recover()
{
    CThingCreatureBase* creature = PCreature;
    if (creature->m_state == 1) {
        ((CThingAICreature*)creature)->SuspendAI(false, 0);
        creature->PPhysics->SetEnabled(true);
        creature->PPhysics->Wake();
    }
    PCreature->SetCurrentAction(CCombatAction_GenericStrikeResponseKnockdownRecover(PCreature, false));
    CTCCreatureModeManager* modes;
    PCreature->GetInterface(&modes, 0x31);
    modes->RemoveMode(0x39);
}

}