// Leaf: ?PerformAction@CCreatureAction_TrollProjectileAttack@@UAEXXZ
// CCreatureAction_TrollProjectileAttack::PerformAction() -- whack the ground, then create a SHOT_TROLL_CRACK_IN_GROUND shot from the troll at its target with the troll's shot accuracy
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C6430, length 187 bytes (+ int3 padding), plain `ret` (virtual).
// Callees: CCreatureAction_TrollWhackGroundBase::WhackGround @ 0x008C61C0, CBaseIntelligentPointer::GetPItem @ 0x00A01B50,
// CThingCreatureBase::GetShotAccuracyPercentage @ 0x00663B10, CCharString::CCharString(const char*, long) @ 0x0099EBF0,
// CCreatureActionBase::GetPWorld @ 0x00692940 (manifest label is STL noise), CDefinitionManager::GetDefGlobalIndexFromName
// @ 0x009AD410 (the world's definition manager at +0x10), CCharString::~CCharString @ 0x0099EAE0,
// CreateShot(long, CThing*, CThing*, CThing*, float, float, float, CDefPointer<CMeleeCombatAbilityDef>*, C3DVector*,
// CRightHandedSet*) @ 0x007C0AD0 (`__fastcall`, `ret 20h`).
// Shape: the accuracy is a named long converted with `fild` at the call; the definition manager is read into a local after
// the name string is built (fetched before the argument push); the zeroed CDefPointer passed by address lives in a SIBLING
// block of the string's, so both share one frame word, and is released at the block end through the def's inline
// ReleaseTemporary on its ref-count base at +4 (null test kept, null store elided); the troll is a local fetched before the
// stack arguments.
// Layout: owner CIntelligentPointer +8, target +0xa8.
class C3DVector;
class CRightHandedSet;

class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};

class CDefinitionManager { public:
    long GetDefGlobalIndexFromName(const CCharString& name) const;   // 0x009AD410
};
class CWorld { public:
    unsigned char       _pad[0x10];
    CDefinitionManager* PDefinitionManager;            // +0x10
};

struct CRefCounted {                                   // second base of the def: the count at +4
    long m_count;
    void DecRef() { --m_count; }
    long GetRefCount() const { return m_count; }
};
struct CDefVirtual {
    virtual void v00();
    virtual void Destroy();                            // slot 1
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

class CThing { public: };
class CThingCreatureBase : public CThing { public:
    long GetShotAccuracyPercentage() const;            // 0x00663B10 ?GetShotAccuracyPercentage@CThingCreatureBase@@QBEJXZ (Ego_r.pdb + FableWin.pdb, const; name-fix 2026-11-12)
};

namespace NThingShot { CThing* __fastcall CreateShot(long, CThing*, CThing*, CThing const*, float, float, float, CDefPointer<CMeleeCombatAbilityDef const> const&, C3DVector const*, CRightHandedSet const*); }   // 0x007C0AD0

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

class CCreatureAction_TrollWhackGroundBase {
public:
    virtual void PerformAction();
    unsigned char           _pad04[4];
    CIntelligentPointer<CThingCreatureBase> PCreature;                 // +0x08
    unsigned char           _pad10[0xa8 - 0x10];
    CIntelligentPointer<CThingCreatureBase> PTarget;                   // +0xa8
    unsigned char           _padb0[0x114 - 0xb0];
private: void WhackGround(); friend class CCreatureAction_TrollProjectileAttack;   // 0x008C61C0, PDB AAE (private)
};

class CCreatureAction_TrollProjectileAttack : public CCreatureAction_TrollWhackGroundBase {
public:
    virtual void PerformAction();
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00692940 ?GetWorld@CCreatureActionBase@@IAEAAVCWorld@@XZ (was ?GetPWorld@CCreatureAction_TrollWhackGroundBase@@QBEPAVCWorld@@XZ)
class CCreatureAction_TrollProjectileAttack;
class CCreatureActionBase { public: protected: CWorld& GetWorld(); public: friend class ::CCreatureAction_TrollProjectileAttack; };
void CCreatureAction_TrollProjectileAttack::PerformAction()
{
    WhackGround();
    long accuracy = PCreature.GetPItem()->GetShotAccuracyPercentage();
    long shotIndex;
    {
        CCharString name("SHOT_TROLL_CRACK_IN_GROUND", -1);
        CDefinitionManager* manager = (&reinterpret_cast<CCreatureActionBase*>(this)->GetWorld())->PDefinitionManager;
        shotIndex = manager->GetDefGlobalIndexFromName(name);
    }
    {
        CDefPointer<CMeleeCombatAbilityDef> ability;
        CThing* troll = PCreature.GetPItem();
        NThingShot::CreateShot(shotIndex, troll, 0, (CThing const*)(PTarget.GetPItem()), (float)accuracy, 1.0f, 1.0f, *(CDefPointer<CMeleeCombatAbilityDef const> const*)(&ability), (C3DVector const*)0, (CRightHandedSet const*)0);
    }
}