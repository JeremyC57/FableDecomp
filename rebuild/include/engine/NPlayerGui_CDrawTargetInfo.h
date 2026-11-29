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
    void Draw(const CEnginePrimitivePrepareInfo& info);
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWTARGETINFO_HP15_DECLS
    // HP15 opt-in (2026-11-29, RHP7-6 / RHP12-3): add-only, non-virtual, both PDB sets: ?OnEventAttack@CDrawTargetInfo@NPlayerGui@@QAEXXZ
    // (the CPlayerGui::OnEventAttack 0x004379B0 forward's callee). Declaration only.
    void OnEventAttack();                                                // 0x00644587
#endif
private:
    CFadeInFadeOutBase AttackAlphaFade;
    CFadeInFadeOutBase BlockAlphaFade;
};
}
#endif
#endif
