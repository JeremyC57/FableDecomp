// NTCScriptedControl::CActionFollowCreature::OnActivate() -- make the creature able to move, swap its physics component for a navigator (keeping the old one), start sneaking behind a sneaking target, and remember/clear the pushable flag
// Layout: CActionFollowCreature offsets are the PDB's (+0xC PTargetThing, +0x18 PTCOldPhysics, +0x25/+0x26); +8 is the base's activated flag;
// the creature is re-read through the owning control at +4 (its +4), as in the landed CActionLeadCreature::OnActivate 0x007122D0.
// Leaf: ?OnActivate@CActionFollowCreature@NTCScriptedControl@@UAEXXZ
// Naming (WN1D, wfn1 P4, 2026-12-01): the snapshot passed to CThing::AddTC 0x004C9D60 is the PDB CTCParamsPhysicsBase (RTTI : CTCParamsBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x0125C818) from engine/CTCParamsPhysicsBase.h, built inline as in the landed 0x00714370
//   (FABLE_RETAIL_CTCPARAMSPHYSICSBASE_INLINE_CTOR); AddTC takes it by pointer (Ego_r + FableWin
//   ?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z). Was the made-up CPhysicsSnapshot by reference (the same push of
//   the frame address) and the row-local CBaseClassNonCopyable; the physics slot 72 returns the CRightHandedSet (GetRHSet, as 0x00714370).
//   The emitted tables are now ??_7CTCParamsPhysicsBase@@6B@ / ??_7CTCParamsBase@@6B@ (RTTI spellings; was ??_7CPhysicsSnapshot@@6B@, T3 nf480).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// PDB spelling (sweep 3): the class lives in namespace NTCScriptedControl with the Ego_r CActionBase member PTCScript (+0x04);
//   OnActivate is its virtual (?OnActivate@CActionFollowCreature@NTCScriptedControl@@UAEXXZ) and 0x00713D50 is the private
//   SetAsSneaking (?SetAsSneaking@CActionFollowCreature@NTCScriptedControl@@AAEX_N@Z, was an invented global SetSneaking).
//   Same bytes.
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
#include "fable_compiler.h"
class CCharString {
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);     // 0x0099EBF0
    ~CCharString();                                  // 0x0099EAE0
    bool operator!=(const char* text) const;         // 0x0099E960
};
class CTCBase;
#include "engine/C3DVector.h"
struct CBoundingBox { C3DVector Min, Max; };

#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_INLINE_CTOR
#include "engine/CTCParamsPhysicsBase.h"

class CTCPhysicsBase { public:
    virtual ~CTCPhysicsBase();   // slot 0 (+0x0)
    virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008();
    virtual void v009(); virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016();
    virtual void v017(); virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021();
    virtual CCharString GetName() const;   // slot 22 (+0x58)
    virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030();
    virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038();
    virtual void v039(); virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046();
    virtual void v047(); virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059(); virtual void v060(); virtual void v061(); virtual void v062();
    virtual void v063(); virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069(); virtual void v070();
    virtual void v071();
    virtual const CRightHandedSet& GetRHSet();   // slot 72 (+0x120)
    virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079(); virtual void v080();
    virtual void v081(); virtual void v082();
    virtual bool IsPushableByHero();   // slot 83 (+0x14c)
    virtual void SetPushableByHero(bool pushable);   // slot 84 (+0x150)
    char _pad04[0xc - 0x4];
    C3DVector Position;                              // +0x0C
};

class CTCStealth { public: char _pad[0xf]; bool Sneaking; };   // interface 0x36

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    void*               __vftable;                   // +0x00
    unsigned char       _pad04[0x20 - 0x04];
    unsigned long       UsingComponents[9];          // +0x20 bitset<274>
    CInterfaceMap       Components;                  // +0x44
    unsigned char       _pad54[0xc];
    CTCPhysicsBase*     PPhysics;                    // +0x60
    CTCBase* AddTC(const CCharString& name, bool b, const CTCParamsBase* params);   // 0x004C9D60 (Ego_r + FableWin)
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (UsingComponents[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &Components;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};

// Naming (NF439 gen, 2026-11-25): callee 0x0085F3E0 binds its PDB spelling ?IsAbleToMove@NCreatureMode@@YI_NABVCThing@@@Z (T1 target; was the free stand-in ?IsAbleToMove@@YI_NPAVCThing@@@Z).
namespace NCreatureMode { bool __fastcall IsAbleToMove(CThing const& creature); }
// Naming (NF439 gen, 2026-11-25): callee 0x0085F600 binds its PDB spelling ?RemoveMovementBlockingModes@NCreatureMode@@YIXAAVCThing@@@Z (T1 target; was the free stand-in ?RemoveMovementBlockingModes@@YIXPAVCThing@@@Z).
namespace NCreatureMode { void __fastcall RemoveMovementBlockingModes(CThing& creature); }

class CScriptThing { public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010();
    virtual CThing* GetThing() const;   // slot 11 (+0x2c)
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039(); virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual bool IsAlive() const;   // slot 75 (+0x12c)
    long _a, _b;
};

class CTCScriptedControl { public: void* __vftable; CThing* ParentThing; };   // CTCBase: ParentThing +0x04

namespace NTCScriptedControl {
class CActionFollowCreature {
public:
    virtual void OnActivate();                       // vptr +0x00 (UAE: the action's virtual OnActivate)
    CTCScriptedControl* PTCScript;                   // +0x04 (Ego_r CActionBase)
    bool Activated;                                  // +0x08
    CScriptThing PTargetThing;                       // +0x0C
    CTCPhysicsBase* PTCOldPhysics;                   // +0x18
    bool Sneaking;                                   // +0x1C
    float FollowRange;                               // +0x20
    bool AddedStealthTC;                             // +0x24
    bool AvoidDynamicObstacles;                      // +0x25
    bool PreviousPushableByHero;                     // +0x26
    bool Running;                                    // +0x27
private:
    void SetAsSneaking(bool sneaking);               // 0x00713D50 (Ego_r ?SetAsSneaking@CActionFollowCreature@NTCScriptedControl@@AAEX_N@Z)
};
} // namespace NTCScriptedControl

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00686FA0 ?Clone@CTCBase@@QAEPAV1@XZ (was ?Clone@CTCPhysicsBase@@QAEPAV1@XZ)
class CTCBase { public: CTCBase* Clone(); };
void NTCScriptedControl::CActionFollowCreature::OnActivate()
{
    Activated = true;
    if (!NCreatureMode::IsAbleToMove(*(PTCScript->ParentThing)))
        NCreatureMode::RemoveMovementBlockingModes(*(PTCScript->ParentThing));
    PTCOldPhysics = 0;
    CTCPhysicsBase* physics = PTCScript->ParentThing->PPhysics;
    if (physics->GetName() != "CTCPhysicsNavigator") {
        PTCOldPhysics = reinterpret_cast<CTCPhysicsBase*>(reinterpret_cast<CTCBase*>(physics)->Clone());
        C3DVector position = physics->Position;
        CRightHandedSet rhs = physics->GetRHSet();
        CTCParamsPhysicsBase params(position, rhs);
        CCharString navigatorName("CTCPhysicsNavigator");
        PTCScript->ParentThing->AddTC(navigatorName, true, &params);
    }
    CTCStealth* stealth;
    if (PTargetThing.IsAlive() && PTargetThing.GetThing()->GetInterface(&stealth, 0x36) && stealth->Sneaking)
        SetAsSneaking(true);
    if (!AvoidDynamicObstacles) {
        PreviousPushableByHero = PTCScript->ParentThing->PPhysics->IsPushableByHero();
        PTCScript->ParentThing->PPhysics->SetPushableByHero(false);
    }
}