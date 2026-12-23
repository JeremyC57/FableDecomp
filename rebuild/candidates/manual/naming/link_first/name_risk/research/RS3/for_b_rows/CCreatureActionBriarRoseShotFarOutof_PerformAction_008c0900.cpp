// CCreatureAction_BriarRoseShotFarOutof::PerformAction() -- fetch the creature's weapon sub-def and its shot def, create the shot thing at the creature's WEAPON_FOCUS_01 dummy, keep it in PShot, add its named shot TC and Init it (shooter = creature, target = PTarget, the creature's shot accuracy), then release both defs
// Leaf: ?PerformAction@CCreatureAction_BriarRoseShotFarOutof@@UAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C0900, length 513 bytes (+ int3 padding), virtual (vtable 0x012807A4 slot 3), plain `ret`.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CDefClassBase::GetSubDef<CWeaponDef> @ 0x0042B1A6 (the body pushes
//   "CWeaponDef"; same-TU out-only stand-in here), CCreatureActionBase::GetPWorld @ 0x00692940 (manifest "_Dest_val<...>" label is
//   propagated), CDefinitionManager::GetDef<T> @ 0x0078B230 (same-TU out-only stand-in), CThing::GetPos @ 0x004C73D0,
//   CCharString::CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CTCGraphicAppearance::GetDummyObject
//   @ 0x004C08C0, the `__fastcall` thing factory Create @ 0x00703210, CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem
//   @ 0x00A01B90 / dtor @ 0x00A01C10, CThingCreatureBase::GetShotAccuracyPercentage @ 0x00663B10, CDefStringTable::GetString
//   @ 0x009D49B0 on GDefStringTable 0x013CA828, CThing::AddTC @ 0x004C9D60, CTCShotDefinitionBase::Init @ 0x007C0690.
// Shape: both def out words go to same-TU out-only stand-ins, so VC7.1 knows their addresses do not escape. The weapon def
//   stays in its frame word and is released by hand at the end (`dec [ecx+4]; jne`, no null test). The shot def's out word
//   lives in an inner block and is copied into a register local (ebx, first loaded at the Create call, after ebx served as
//   the zero register), so the out word's slot is reused by the CIntelligentPointer temporary, the TC name and the ability
//   pointer. The dummy lookup and Create go through forceinline wrappers that take the creature (the string temporary is
//   built first, then GetPItem, then the pushes; the appearance is loaded into a named local). `accuracy` is declared at
//   the top of the if-block, ahead of the PShot assignment, so it shares the string temporaries' word. The TC name is a
//   named local in its own block (built before the AddTC pushes and re-addressed with `lea`). The shot def goes by value
//   to Init (inline copy: store and ++RefCount in the argument slot); the ability pointer is a zeroed CDefPointer released
//   through the ref-count base's inline accessors (the CCreatureAction_TrollProjectileAttack 0x008C6430 model).
// Layout: engine/CCreatureAction_BriarRoseShotFarOutof.h puts PShot at the PDB's +0x12c; retail CCombatActionBase is 0x114
//   bytes (landed ctor 0x008C39A0 stores PShot's vtable at +0x114), so `this` is modelled locally with PShot at +0x114.
//   CWeaponDef +0xa0 = Shot index, CThingShotDef +0x60 = TC name string index and +0x7c = thing def index (retail offsets).
// Name fix (agentNF6 2026-11-10): NGraphicAppearance::CTCGraphicAppearance::GetDummyObject 0x004C08C0 is ?GetDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@M@Z (Ego_r.pdb / FableWin.pdb): namespace NGraphicAppearance, const, position and orientation by reference.
#include "fable_compiler.h"
#include "engine/C3DVector.h"
class CRightHandedSet { public: C3DVector First; C3DVector Second; };

class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};

class CDefStringTable { public:
    CCharString GetString(long index) const;                 // 0x009D49B0
};
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21)               // 0x013CA828

struct CDefBase {
    virtual void v00();
    virtual void Destroy();                            // slot 1
    long RefCount;                                     // +0x04
    void Release() { if (--RefCount == 0) Destroy(); }
};
class CWeaponDef : public CDefBase { public:
    unsigned char _pad08[0xa0 - 0x08];
    long Shot;                                         // +0xa0
};
class CThingShotDef : public CDefBase { public:
    unsigned char _pad08[0x60 - 0x08];
    long TCName;                                       // +0x60
    unsigned char _pad64[0x7c - 0x64];
    long Thing;                                        // +0x7c
};

template <class T> struct CDefPointerByValue {
    T* m_p;
    CDefPointerByValue(T* p) : m_p(p) { ++p->RefCount; }
    CDefPointerByValue(const CDefPointerByValue& o) : m_p(o.m_p) { ++m_p->RefCount; }
    ~CDefPointerByValue();
};

struct CRefCounted {
    long m_count;
    void DecRef() { --m_count; }
    long GetRefCount() const { return m_count; }
};
struct CDefVirtual {
    virtual void v00();
    virtual void Destroy();
};
class CMeleeCombatAbilityDef : public CDefVirtual, public CRefCounted { public:
    void ReleaseTemporary()
    {
        DecRef();
        if (GetRefCount() == 0)
            Destroy();
    }
};
template <class T> class CDefPointer { public:
    T* m_p;
    CDefPointer() : m_p(0) { }
    ~CDefPointer()
    {
        if (m_p) {
            m_p->ReleaseTemporary();
            m_p = 0;
        }
    }
};

// agentNF15: the GetSubDef out slot is CDefPointer<const CWeaponDef> (Ego_r.pdb member template), released by hand: a dtor-less
//   specialisation that reads as the raw pointer (the landed agentNF14 idiom for hand-released out slots).
template <> class CDefPointer<const CWeaponDef> { public:
    CWeaponDef* Object;
    CDefPointer() : Object(0) { }
    CWeaponDef* operator->() const { return Object; }
    operator CWeaponDef*() const { return Object; }
};
class CDefClassBase { public:
    template <class T> bool GetSubDef(CDefPointer<const T>* out) const;   // 0x0042B1A6 GetSubDef<CWeaponDef> (Ego_r.pdb member template)
};
void* FindSubDef_CWeaponDef(const CDefClassBase* def);
#pragma auto_inline(off)
template <> __declspec(noinline) bool CDefClassBase::GetSubDef<CWeaponDef>(CDefPointer<const CWeaponDef>* out) const
{
    void* found = FindSubDef_CWeaponDef(this);
    if (!found)
        return false;
    out->Object = (CWeaponDef*)found;
    return true;
}
#pragma auto_inline(on)

class CDefinitionManager { public:
    bool GetDef(long index, CThingShotDef** out);      // 0x0078B230
};
void* FindDef_CThingShotDef(CDefinitionManager* manager, long index);
#pragma auto_inline(off)
__declspec(noinline) bool CDefinitionManager::GetDef(long index, CThingShotDef** out)
{
    void* found = FindDef_CThingShotDef(this, index);
    if (!found)
        return false;
    *out = (CThingShotDef*)found;
    return true;
}
#pragma auto_inline(on)

class CWorld { public:
    unsigned char       _pad[0x10];
    CDefinitionManager* PDefinitionManager;            // +0x10
};

class CTCBase;
class CTCParamsBase;
namespace NGraphicAppearance {
class CTCGraphicAppearance { public:
    bool GetDummyObject(const CCharString& name, long index, unsigned long flags, C3DVector& position, CRightHandedSet& orientation, float scale) const;   // 0x004C08C0
};
}
using NGraphicAppearance::CTCGraphicAppearance;
class CThing { public:
    unsigned char         _pad0[0x64];
    CTCGraphicAppearance* PGraphicAppearance;          // +0x64
    unsigned char         _pad68[0x70 - 0x68];
    CDefClassBase*        PDef;                        // +0x70
    unsigned char         _pad74[0x90 - 0x74];
    signed char           PlayerNumber;                // +0x90
    const C3DVector& GetPos() const;              // 0x004C73D0
    CTCBase* AddTC(const CCharString& name, bool init, const CTCParamsBase* params);   // 0x004C9D60
};
FABLE_FORCEINLINE bool GetDummyObject(const CThing* thing, const CCharString& name, C3DVector* position, CRightHandedSet* orientation)
{
    CTCGraphicAppearance* appearance = thing->PGraphicAppearance;
    return appearance->GetDummyObject(name, 0, 0, *position, *orientation, 1.0f);
}
class CThingCreatureBase : public CThing { public:
    long GetShotAccuracyPercentage() const;            // 0x00663B10 ?GetShotAccuracyPercentage@CThingCreatureBase@@QBEJXZ (Ego_r.pdb + FableWin.pdb, const; name-fix 2026-11-12)
};
class CThingObject;
class CThingObject { public:
    static CThingObject* __fastcall Create(long a0, C3DVector const&a1, long a2, CRightHandedSet const*a3, unsigned long a4, CCharString const&a5);   // 0x00703210 (Ego_r.pdb ?Create@CThingObject@@SIPAV1@JABVC3DVector@@JPBVCRightHandedSet@@KABVCCharString@@@Z)
};
FABLE_FORCEINLINE CThing* CreateThingObject(const long& defIndex, const C3DVector& position, const CThing* creature, const CCharString& name)
{
    return ((CThing*)CThingObject::Create(defIndex, *(&position), creature->PlayerNumber, 0, 0, name));
}

struct CTCShotDefinitionBase {
    void Init(CDefPointerByValue<CThingShotDef> def, CThing* shooter, CThing* origin, CThing* target, float accuracy,
              float a, float b, CDefPointer<CMeleeCombatAbilityDef>* ability);   // 0x007C0690
};

// Naming (NF480 gen, 2026-11-28): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / both PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00A01B90 ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z (was ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCThing@@@Z)
class CBaseObject;
struct CBaseIntelligentPointer {
    
    CThingCreatureBase* m_pItem;
    CBaseIntelligentPointer();                         // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                        // 0x00A01C10
    CThingCreatureBase* GetPItem() const;              // 0x00A01B50
    void SetPItem(CBaseObject*);                       // 0x00A01B90
};
template <class T> class CIntelligentPointer;
class CThing;
template <> class CIntelligentPointer<CThing> : public CBaseIntelligentPointer { public:   // CIntelligentPointer<CThing>, vtable 0x01238C6C
    
    CIntelligentPointer() { }
    CIntelligentPointer(CThing* item) { SetPItem(reinterpret_cast<CBaseObject*>(item)); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other) { SetPItem(reinterpret_cast<CBaseObject*>(other.GetPItem())); return *this; }
};

class CCombatActionBase { public:
    virtual void PerformAction();
    unsigned char           _pad04[4];
    CBaseIntelligentPointer PCreature;                 // +0x08
    unsigned char           _pad10[0xa8 - 0x10];
    CBaseIntelligentPointer PTarget;                   // +0xa8
    unsigned char           _padb0[0x114 - 0xb0];
};

class CCreatureAction_BriarRoseShotFarOutof : public CCombatActionBase { public:
    CIntelligentPointer<CThing> PShot;                         // +0x114 (PDB +0x12c)
    virtual void PerformAction();
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00692940 ?GetWorld@CCreatureActionBase@@IAEAAVCWorld@@XZ (was ?GetPWorld@CCombatActionBase@@QBEPAVCWorld@@XZ)
class CCreatureAction_BriarRoseShotFarOutof;
class CCreatureActionBase { public: protected: CWorld& GetWorld(); public: friend class ::CCreatureAction_BriarRoseShotFarOutof; };
void CCreatureAction_BriarRoseShotFarOutof::PerformAction()
{
    CDefPointer<const CWeaponDef> weaponDef;
    CDefClassBase* creatureDef = PCreature.GetPItem()->PDef;
    creatureDef->GetSubDef(&weaponDef);
    CThingShotDef* shotDef;
    {
        CThingShotDef* out = 0;
        CDefinitionManager* manager = (&reinterpret_cast<CCreatureActionBase*>(this)->GetWorld())->PDefinitionManager;
        manager->GetDef(weaponDef->Shot, &out);
        shotDef = out;
    }
    C3DVector position = PCreature.GetPItem()->GetPos();
    CRightHandedSet orientation;
    GetDummyObject(PCreature.GetPItem(), "WEAPON_FOCUS_01", &position, &orientation);
    CThing* thing = CreateThingObject(shotDef->Thing, position, PCreature.GetPItem(), "");
    if (thing) {
        long accuracy;
        PShot = CIntelligentPointer<CThing>(thing);
        accuracy = PCreature.GetPItem()->GetShotAccuracyPercentage();
        CTCShotDefinitionBase* shot;
        {
            CCharString name = GDefStringTable.GetString(shotDef->TCName);
            shot = (CTCShotDefinitionBase*)PShot.GetPItem()->AddTC(name, true, 0);
        }
        {
            CDefPointer<CMeleeCombatAbilityDef> ability;
            CThing* creature = PCreature.GetPItem();
            shot->Init(shotDef, creature, 0, PTarget.GetPItem(), (float)accuracy, 1.0f, 0.0f, &ability);
        }
    }
    shotDef->Release();
    weaponDef->Release();
}