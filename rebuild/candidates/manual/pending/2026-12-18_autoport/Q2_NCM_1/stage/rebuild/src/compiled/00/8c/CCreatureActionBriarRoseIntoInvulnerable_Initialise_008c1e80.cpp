// CCreatureAction_BriarRoseIntoInvulnerable::Initialise() -- animation "INVULNERABLE_INTO", base Initialise, then (mode manager present, enemy alive) push a new CModeBriarRoseTeleportInvulnerable(owner, enemy) onto the owner's mode manager
// Leaf: ?Initialise@CCreatureAction_BriarRoseIntoInvulnerable@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C1E80, length 225 bytes (+ int3 padding), plain `ret` (virtual, no arguments).
// Callees: CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0 ("INVULNERABLE_INTO" @ 0x0128033C), SetCombatAnimation 0x008574D0,
// CCombatActionBase::Initialise 0x00857520 (direct), CBaseIntelligentPointer::GetPItem 0x00A01B50, CVectorMap::LowerBound 0x0040F020
// (inlined GetInterface 0x31 = CTCCreatureModeManager, bit 17 of +0x24), operator new 0x00BFEA1A (0x88 bytes),
// NCreatureMode::CModeBriarRoseTeleportInvulnerable::CModeBriarRoseTeleportInvulnerable(CThing&, CThingCreatureBase&) 0x008C35D0,
// CCountedPointer<CModeBase>::CCountedPointer(CModeBase*) 0x00718A00 (out of line here: built in the argument area, `sub esp,8 ;
// mov ecx,esp`), CTCCreatureModeManager::AddMode(CCountedPointer<CModeBase>) 0x0073ACC0.
// Shape: as the landed CCombatAction_FallStunned::Initialise 0x008ED950; the owner argument goes through the intelligent pointer's
// inline `operator CThing*()` (evaluated before the plain enemy GetPItem, as the in-chunk 0x008F4320 / 0x008F41D0), which also
// spills the out-parameter manager to the frame; the `new` null test selects 0 for the counted pointer.
// Layout: PEnemy (CIntelligentPointer<CThingCreatureBase>) at retail +0x114 (PDB +0x12c); thing byte +0x91 bit 0 = dead.
// Naming (NF144, 2026-11-20; q6408): the local empty `struct CModeBase { };` and the local CTCCreatureModeManager replaced by the shared
//   engine/CTCCreatureModeManager.h (ADDMODEPOINTER, nested CModeBase); 0x0073ACC0 now binds the Ego_r.pdb
//   ?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z (was ...QAE_NV?$CCountedPointer@UCModeBase@@@@@Z) and
//   0x00718A00 the FableWin.pdb ??0?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@QAE@PAVCModeBase@CTCCreatureModeManager@@@Z (was
//   ??0?$CCountedPointer@UCModeBase@@@@QAE@PAUCModeBase@@@Z). The header-less mode class keeps its token and its constructor spelling, now on
//   the shared CModeBase (the landed 0x0096DBC0 shape), its pad resized so sizeof stays the retail allocation.
// Naming (PLAN7 Q2, 2026-12-18): the mode class now sits in NCreatureMode and its constructor takes references, the PDB spelling
//   ??0CModeBriarRoseTeleportInvulnerable@NCreatureMode@@QAE@AAVCThing@@AAVCThingCreatureBase@@@Z of 0x008C35D0 (was the global pointer form).
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
class CTCBase;
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingCreatureBase : public CThing { public: };

class CBaseObject;
struct CBaseIntelligentPointer {
    void*   __vftable;
    CThing* m_pItem;                            // +0x04
    CBaseObject* GetPItem() const;                   // 0x00A01B50
    operator CThing*() const { return ((CThing*)GetPItem()); }
};
struct CIntelligentPointerCreature : CBaseIntelligentPointer {   // CIntelligentPointer<CThingCreatureBase>
    CThingCreatureBase* GetPItem() const { return (CThingCreatureBase*)CBaseIntelligentPointer::GetPItem(); }
};

#include "engine/CTCCreatureModeManager.h"
#include "engine/CCountedPointer.h"
namespace NCreatureMode {
struct CModeBriarRoseTeleportInvulnerable : CTCCreatureModeManager::CModeBase {
    unsigned char _pad[0x88 - 0x1c];
    CModeBriarRoseTeleportInvulnerable(CThing& owner, CThingCreatureBase& enemy);   // 0x008C35D0
    virtual unsigned long GetType() const;
};
}

class CCombatActionBase {
public:
    virtual void Initialise();                  // 0x00857520
    unsigned char           _pad04[4];
    CBaseIntelligentPointer PCreature;          // +0x08
    unsigned char           _pad10[0x114 - 0x10];
    void SetCombatAnimation(const CCharString& name);   // 0x008574D0
};

class CCreatureAction_BriarRoseIntoInvulnerable : public CCombatActionBase {
public:
    CIntelligentPointerCreature PEnemy;         // +0x114 (PDB +0x12c)
    virtual void Initialise();
};

void CCreatureAction_BriarRoseIntoInvulnerable::Initialise()
{
    {
        CCharString name("INVULNERABLE_INTO");
        SetCombatAnimation(name);
    }
    CCombatActionBase::Initialise();
    CTCCreatureModeManager* modeManager;
    if (((CThing*)PCreature.GetPItem())->GetTC(TCI_ENTITY_MODE_MANAGER, &modeManager) && PEnemy.GetPItem() && !PEnemy.GetPItem()->IsDead())
        modeManager->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeBriarRoseTeleportInvulnerable(*(CThing*)PCreature, *PEnemy.GetPItem())));
}