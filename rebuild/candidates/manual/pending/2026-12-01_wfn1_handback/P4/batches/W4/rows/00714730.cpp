// NTCScriptedControl::CActionMoveTo::OnCleanup() -- free the claimed action point, restore the old physics component, the pushable flag and the creature's navigation state
// Leaf: ?OnCleanup@CActionMoveTo@@QAEXXZ
// Naming (WN1D, wfn1 P4, 2026-12-01): the snapshot passed to CThing::AddTC 0x004C9D60 is the PDB CTCParamsPhysicsBase (RTTI : CTCParamsBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x0125C818) from engine/CTCParamsPhysicsBase.h, built inline as in the landed 0x00714370
//   (FABLE_RETAIL_CTCPARAMSPHYSICSBASE_INLINE_CTOR); AddTC takes it by pointer (Ego_r + FableWin
//   ?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z). Was the made-up CPhysicsSnapshot by reference (the same push of
//   the frame address) and the row-local CBaseClassNonCopyable; the physics slot 72 returns the CRightHandedSet (GetRHSet, as 0x00714370).
//   The emitted tables are now ??_7CTCParamsPhysicsBase@@6B@ / ??_7CTCParamsBase@@6B@ (RTTI spellings; was ??_7CPhysicsSnapshot@@6B@, T3 nf480).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Layout: CActionMoveTo offsets are the PDB's (+0x24 PTargetThing, +0x34 PTCOldPhysics, +0x45/+0x46/+0x48/+0x4c); the creature is
// re-read through the owning control at +4 (its +4), as in the landed CActionLeadCreature::OnActivate 0x007122D0.
// Callee respelled (NF154, PRIORITY q4260): 0x006CB6B0 is ?InterruptNavigation@CTCCreatureNavigation@@QAEXXZ (Ego_r.pdb 0x007010F0 /
//   FableWin.pdb 0x02478510; the interface-7 component is CTCCreatureNavigation, TCI_NAVIGATION; the body forwards to PNavigator +0xC
//   slot 18 Interrupt), declared by engine/CTCCreatureNavigation.h; was the stand-in ?ResetNavigation@CTCNavigator@@QAEXXZ.
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
#include "fable_compiler.h"
class CCharString {
public:
    void* PStringData;
    ~CCharString();                                  // 0x0099EAE0
};
class CTCBase;
#include "engine/C3DVector.h"
struct CBoundingBox { C3DVector Min, Max; };

#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_INLINE_CTOR
#include "engine/CTCParamsPhysicsBase.h"
struct CPhysicsObject {
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059(); virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual const CRightHandedSet& GetRHSet();   // slot 72 (+0x120)
    virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079(); virtual void v080();
    virtual void v081(); virtual void v082(); virtual void v083();
    virtual void SetPushableByHero(bool pushable);   // slot 84 (+0x150)
    char _pad04[0xc - 0x4];
    C3DVector Position;                              // +0x0C
};

class CTCPhysicsBase { public:
    virtual ~CTCPhysicsBase();   // slot 0 (+0x0)
    virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008();
    virtual void v009(); virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016();
    virtual void v017(); virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021();
    virtual CCharString GetName() const;   // slot 22 (+0x58)
};

struct CTCUserActionPointBase {
public:
    void SetActionPointAsFree(long a0);   // 0x007FEF40 (Ego_r.pdb ?SetActionPointAsFree@CTCUserActionPointBase@@QAEXJ@Z)
public:  };   // 0x007FEF40
#include "engine/CTCCreatureNavigation.h"

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    void*               __vftable;                   // +0x00
    unsigned char       _pad04[0x20 - 0x04];
    unsigned long       UsingComponents[9];          // +0x20 bitset<274>
    CInterfaceMap       Components;                  // +0x44
    unsigned char       _pad54[0xc];
    CPhysicsObject*     PPhysics;                    // +0x60
    unsigned char       _pad64[0x91 - 0x64];
    unsigned char       Flags91;                     // +0x91
    CTCBase* AddTC(const CCharString& name, bool b, const CTCParamsBase* params);   // 0x004C9D60 (Ego_r + FableWin)
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (UsingComponents[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &Components;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};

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

struct CCreaturePointer { void* __vftable; CThing* PThing; };

class CActionMoveTo {
public:
    void* __vftable;                                 // +0x00
    CCreaturePointer* PControl;                      // +0x04
    char _pad08[0x24 - 0x08];
    CScriptThing PTargetThing;                       // +0x24
    bool UseTargetThing;                             // +0x30
    CTCPhysicsBase* PTCOldPhysics;                   // +0x34
    char _pad38[0x45 - 0x38];
    bool AvoidDynamicObstacles;                      // +0x45
    bool PreviousPushableByHero;                     // +0x46
    bool UseActionPoint;                             // +0x47
    long ActionPointIndex;                           // +0x48
    bool GotActionPointIndex;                        // +0x4C
    void OnCleanup();
};

void CActionMoveTo::OnCleanup()
{
    if (GotActionPointIndex && PTargetThing.IsAlive()) {
        CTCUserActionPointBase* user;
        PTargetThing.GetThing()->GetInterface(&user, 0x2d);
        ((CTCUserActionPointBase*)user)->SetActionPointAsFree(ActionPointIndex);
    }
    if (PTCOldPhysics) {
        CPhysicsObject* physics = PControl->PThing->PPhysics;
        C3DVector position = physics->Position;
        CRightHandedSet rhs = physics->GetRHSet();
        CTCParamsPhysicsBase params(position, rhs);
        CThing* thing = PControl->PThing;
        thing->AddTC(PTCOldPhysics->GetName(), true, &params);
        delete PTCOldPhysics;
        PTCOldPhysics = 0;
    }
    if (!AvoidDynamicObstacles) {
        CThing* creature = PControl->PThing;
        if (creature && !(creature->Flags91 & 1))
            creature->PPhysics->SetPushableByHero(PreviousPushableByHero);
    }
    CTCCreatureNavigation* navigator;
    if (PControl->PThing->GetInterface(&navigator, 7))
        navigator->InterruptNavigation();
}