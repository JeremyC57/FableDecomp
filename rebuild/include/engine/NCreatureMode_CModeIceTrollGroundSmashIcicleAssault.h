#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEICETROLLGROUNDSMASHICICLEASSAULT_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEICETROLLGROUNDSMASHICICLEASSAULT_H
#ifdef FABLE_RETAIL_ICICLE_ASSAULT_PASS30
#include "engine/CMainGameComponent.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CSnowTrollDef.h"
#include "engine/CDefPointer.h"
namespace NCreatureMode {
class CModeIceTrollGroundSmashIcicleAssault : public CModeStandBase {
public:
    class CIcicleData {
    public:
        CIcicleData();
#ifdef FABLE_RETAIL_ICICLE_COPY_CTOR_DECL_PASS30
        // The retail vector appender calls the separate copy constructor at 008e2fc0.
        CIcicleData(const CIcicleData&);
#endif
        CIntelligentPointer<CThing> PEffect;
        CIntelligentPointer<CThing> PTrap;
        long EffectTimer;
        long TrapTimer;
        C3DVector Position;
    };
    virtual void FrameUpdate();
#ifdef FABLE_RETAIL_ICICLE_ASSAULT_DEACTIVATE
    virtual void OnDeactivate();
#endif
#ifdef FABLE_RETAIL_ICICLE_ASSAULT_VTABLE
    // Opt-in (account C, 2026-12-24, rows 0x00743BE0 and 0x008C7C00, which emit the class table 0x01268774): slots 2, 4, 5 and 11 and the two-argument constructor, names Ego_r.pdb + FableWin.pdb. Declarations only.
    CModeIceTrollGroundSmashIcicleAssault(CThing& thing, CThing& target);// 0x008C7C00
    virtual void AnimUpdate(CAnimateThing& animation);                   // slot 2, 0x008D6850
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x00743CA0
    virtual void OnActivate();                                           // slot 5, 0x008D7630
    virtual bool IsRemoveOnDeactivate() const;                           // slot 11, 0x00743CB0
#endif
#ifdef FABLE_RETAIL_ICICLE_ASSAULT_ALLOC_DECLS
    // Opt-in (agent BEH58, 2026-12-07, row 0x00743F90 Alloc): declarations only, no layout change, in the PDB spelling (Ego_r + FableWin):
    // ??0CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@AAVCThing@@@Z (0x00743BE0), ?GetType@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@UBEKXZ,
    // ?Alloc@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z.
    CModeIceTrollGroundSmashIcicleAssault(CThing& thing);
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* FABLE_FASTCALL Alloc(CThing& thing);
#endif
private:
    bool IsTimeToQuit() const {
        return Timer > CMainGameComponent::GetConstantFPS() * PDef->SecondsForIcicleAssault && Icicles.empty();
    }
    CIntelligentPointer<CThing> PTarget;
    CAnimFilterOfGroup Filter;
    long Timer;
    CDefPointer<const CSnowTrollDef> PDef;
    std::vector<CIcicleData> Icicles;
    std::vector<C3DVector> ViablePoints;
};
}
FABLE_STATIC_ASSERT_AT(30, sizeof(NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CIcicleData) == 0x24);
FABLE_STATIC_ASSERT_AT(31, sizeof(NCreatureMode::CModeIceTrollGroundSmashIcicleAssault) == 0x9c);
#endif
#endif
