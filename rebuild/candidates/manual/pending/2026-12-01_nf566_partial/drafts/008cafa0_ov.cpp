// CCreatureAction_SummonerFlameSlice::PerformAction() -- PROBE (NF566, header overlay ov/f2: F566-3)
// Leaf: ?PerformAction@CCreatureAction_SummonerFlameSlice@@UAEXXZ
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERFLAMESLICE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERFLAMESLICE_TYPED_OBSTRUCTION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
struct CExplosionDriver {
};
class CThing { public:
    unsigned char     _pad0[0x28];
    unsigned char     m_driverFlags;        // +0x28 bit 1: the driver component is cached
    unsigned char     _pad1[0x5c - 0x29];
    CExplosionDriver* m_pDriver;            // +0x5c
    unsigned char     _pad2[0x91 - 0x60];
    unsigned char     m_flags91;            // +0x91 bit 0: dead
    const C3DVector& GetPos() const;   // 0x004C73D0
    void Kill(bool silent);                 // 0x004C9B80
    bool GetTCDriver(CExplosionDriver** out)
    {
        if (m_driverFlags & 2) {
            *out = m_pDriver;
            return true;
        }
        return false;
    }
};
CThing* __fastcall CreateThing(long defIndex, const C3DVector& position);   // 0x0080C460

#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_SummonerFlameSlice.h"
class CDefinitionManager { public:
    long GetDefGlobalIndexFromName(const CCharString& name) const;   // 0x009AD410
};
class CGameDefinitionManager : public CDefinitionManager { public:
    static CGameDefinitionManager& __fastcall Get();                 // 0x0044C6B0
};
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0080CBF0 ?SetThingAsImmune@CTCDExplosion@@QAEXAAVCThing@@@Z (was ?AddExcludedThing@CExplosionDriver@@QAEXPAVCThing@@@Z)
class CTCDExplosion { public: static CThing* __fastcall Create(long, const C3DVector&); void SetThingAsImmune(CThing&); };
void CCreatureAction_SummonerFlameSlice::PerformAction()
{
    if (reinterpret_cast<CThing*>(PObstruction.CBaseIntelligentPointer::GetPItem()) && !(reinterpret_cast<CThing*>(PObstruction.CBaseIntelligentPointer::GetPItem())->m_flags91 & 1))
        reinterpret_cast<CThing*>(PObstruction.CBaseIntelligentPointer::GetPItem())->Kill(true);
    long explosionIndex;
    {
        CCharString name("THING_EXPLOSION_SUMMONER_FLAME_SLICE_SPHERICAL", -1);
        explosionIndex = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name);
    }
    CThing* explosion = CTCDExplosion::Create(explosionIndex, reinterpret_cast<CThing*>(PCreature.CBaseIntelligentPointer::GetPItem())->GetPos());
    if (explosion && !(explosion->m_flags91 & 1)) {
        CExplosionDriver* driver;
        explosion->GetTCDriver(&driver);
        reinterpret_cast<CTCDExplosion*>(driver)->SetThingAsImmune(*reinterpret_cast<CThing*>(PCreature.CBaseIntelligentPointer::GetPItem()));
    }
}