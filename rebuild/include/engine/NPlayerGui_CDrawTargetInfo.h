#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWTARGETINFO_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWTARGETINFO_H
#ifdef FABLE_RETAIL_TARGET_INFO_PASS30
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CFadeInFadeOutBase.h"
class CEnginePrimitivePrepareInfo;
namespace NPlayerGui {
// The two donor PDBs identify the fields. Native Draw updates them at +0x28 and +0x44.
class CDrawTargetInfo : public CDrawBase {
public:
#ifdef FABLE_RETAIL_DRAW_TARGET_CTOR_PASS33
    CDrawTargetInfo(CPlayerGui&, std::vector<CDrawBase*>&);
#endif
    void Draw(const CEnginePrimitivePrepareInfo& info);
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWTARGETINFO_HP15_DECLS
    // HP15 opt-in (2026-11-29, RHP7-6 / RHP12-3): add-only, non-virtual, both PDB sets: ?OnEventAttack@CDrawTargetInfo@NPlayerGui@@QAEXXZ
    // (the CPlayerGui::OnEventAttack 0x004379B0 forward's callee). Declaration only.
    void OnEventAttack();                                                // 0x00644587
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWTARGETINFO_UNSHEATHE_DECL
    // T1B4 opt-in (2026-12-08, run p4379a0): add-only, non-virtual, Ego_r.pdb 0x006875D6 + FableWin.pdb 0x020FD5A7
    // ?OnEventUnsheatheWeapon@CDrawTargetInfo@NPlayerGui@@QAEXXZ (the CPlayerGui::OnEventUnsheatheWeapon 0x004379A0 forward's callee;
    // landed self of 0x00644526). Declaration only.
    void OnEventUnsheatheWeapon();                                       // 0x00644526
#endif
private:
    CFadeInFadeOutBase AttackAlphaFade;
    CFadeInFadeOutBase BlockAlphaFade;
};
}
#endif
#endif
