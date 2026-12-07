#ifndef FABLE_ENGINE_NCREATUREMODE_CMODESUMMONERSUMMON_H
#define FABLE_ENGINE_NCREATUREMODE_CMODESUMMONERSUMMON_H
// New header (agent BEH42, 2026-12-07, run uMS): NCreatureMode::CModeSummonerSummon : CModeStandBase. Ego_r.pdb / FableWin.pdb type records:
// private members Filter CAnimFilterOfGroup (+0x68), PTarget CIntelligentPointer<CThing> (+0x74), CreatePositions std::vector<C3DVector>
// (+0x7C), Timer long, NumCreated long; retail sizeof 0x90 (operator new 0x90 at 0x008CB0A5; the STLport vector is 12 bytes, so Timer +0x88
// and NumCreated +0x8C; Ego_r 148). Members: the PDB spellings (Ego_r + FableWin): ??0CModeSummonerSummon@NCreatureMode@@QAE@AAVCThing@@0@Z
// (0x008CC0B0), ?GetType@..@@UBEKXZ, ?GetAnimFilter@..@@UBEABVCAnimFilterBase@@XZ, ?OnActivate@..@@UAEXXZ, ?FrameUpdate@..@@UAEXXZ,
// ?OnDeactivate@..@@UAEXXZ, ?StatGetType@..@@SIKXZ (FableWin); the type records' Alloc and one-argument ctor have no symbol in any
// name set and no caller here, so they are not declared; the destructor is
// "public virtual compiler-generated" in both PDBs (R1: not declared; retail's ??1 0x008CC330 stores no vptr). Vtable 0x01282BA0:
// slot 0 ??_G 0x008CC310, 1 GetType 0x008CC160, 3 FrameUpdate 0x008DF9C0, 4 GetAnimFilter 0x008CC170, 5 OnActivate 0x008D68E0,
// 6 OnDeactivate 0x008D6900 (its only reference), the rest CModeStandBase / CModeBase entries. Needs FABLE_RETAIL_CMODEBASE_VIRTUALS,
// FABLE_RETAIL_CMODESTANDBASE (+ _PASS22_VTABLE, _ACTIVATE / _DEACTIVATE for the base calls) and FABLE_RETAIL_CINTELLIGENTPOINTER,
// as engine/NCreatureMode_CModeScreamerSuperAttack.h. No default path (no includer before this run).
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
namespace NCreatureMode {
class CModeSummonerSummon : public CModeStandBase {
public:
    static unsigned long FABLE_FASTCALL StatGetType();
    virtual unsigned long GetType() const;                               // 0x008CC160
    CModeSummonerSummon(CThing& thing, CThing& target);                  // 0x008CC0B0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x008CC170
    virtual void OnActivate();                                           // 0x008D68E0
    virtual void FrameUpdate();                                          // 0x008DF9C0
    virtual void OnDeactivate();                                         // 0x008D6900
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
    CIntelligentPointer<CThing> PTarget;                                 // +0x74
    std::vector<C3DVector> CreatePositions;                              // +0x7c
    long Timer;                                                          // +0x88
    long NumCreated;                                                     // +0x8c
    static void CheckRetailLayout();
};
inline void CModeSummonerSummon::CheckRetailLayout() {
    FABLE_STATIC_ASSERT_AT(40, sizeof(CModeSummonerSummon) == 0x90);
    FABLE_STATIC_ASSERT_AT(41, offsetof(CModeSummonerSummon, PTarget) == 0x74);
    FABLE_STATIC_ASSERT_AT(42, offsetof(CModeSummonerSummon, Timer) == 0x88);
}
}
#endif
