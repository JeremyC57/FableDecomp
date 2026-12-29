#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWQUICKACCESSICONS_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWQUICKACCESSICONS_H
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C2DCoordI.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CGamePlayerInterface.h"
class CEnginePrimitivePrepareInfo;
namespace NParticleEngine { class CParticleEmitter; }

namespace NPlayerGui {
// Ego_d record 0x3DF32 and the Ego_r field layout. Member offsets agree
// with the landed Draw implementation once the STLport vectors are used.
class CDrawQuickAccessIcons : public CDrawBase
{
public:
    virtual void Draw(const CEnginePrimitivePrepareInfo& info);
#ifdef FABLE_RETAIL_PLAYER_GUI_UNIT   // kit C_PGUI_1, row 0x0043A080: public in Ego_r.pdb and FableWin.pdb; declaration only
    void Update();                                                       // 0x0064D6A8
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CLEAREFFECTS_DECL
    // Opt-in (row 0x00438230 CPlayerGui::ClearGui): ?ClearEffects@CDrawQuickAccessIcons@NPlayerGui@@QAEXXZ, in all three PDBs. Declaration only.
    void ClearEffects();                                                 // 0x00645605
#endif
#ifdef FABLE_RETAIL_QUICK_ACCESS_CONSTRUCTION_PASS33
    CDrawQuickAccessIcons(CPlayerGui&, std::vector<CDrawBase*>&);
    virtual void ClearPrimitivesIfNecessary();
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWQUICKACCESSICONS_TOGGLEFLASH
    // Add-only opt-in (rows 0x00643FE4, 0x00437A30): Ego_r.pdb / FableWin.pdb ?ToggleFlash@CDrawQuickAccessIcons@NPlayerGui@@QAEXW4EXboxControllerButton@@_N@Z. Declaration only.
    void ToggleFlash(EXboxControllerButton button, bool flash);
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWQUICKACCESSICONS_HP15_DECLS
    // HP15 opt-in (2026-11-29, RHP7-6 / RHP12-3): add-only, non-virtual, both PDB sets: ?ToggleCharge@CDrawQuickAccessIcons@NPlayerGui@@QAEXJ_N@Z
    // (the CPlayerGui::ToggleQuickAccessCharge 0x00437A10 forward's callee). Declaration only.
    void ToggleCharge(long, bool);                                       // 0x0064D92A
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CHARGE_GRAPHIC_PASS26
private:
    // Ego_r and FableWin spell both private members; the native drawing routine calls activation at 0064B5C1.
    float GetActivationTimeForButton(long button_index);
    void DrawChargeGraphic(const CEnginePrimitivePrepareInfo& info, const C2DVector& button_offset, long button_index);
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWQUICKACCESSICONS_DRAW_DECLS
private:
    // Opt-in (wfm4 STAM, row 0x00652FA4 Draw): add-only declarations of the two private helpers Draw calls, both PDB sets (Ego_r and
    // FableWin): ?DrawEffectAtPos@CDrawQuickAccessIcons@NPlayerGui@@AAEXABVC2DCoordI@@JJ@Z and
    // ?DrawIcon@CDrawQuickAccessIcons@NPlayerGui@@AAEXABVCEnginePrimitivePrepareInfo@@ABVC2DVector@@MJJJ_N@Z, out of line in retail
    // (landed rows 0x0064546F and 0x00645292; Draw calls them at five and two sites). Declarations only.
    void DrawEffectAtPos(const C2DCoordI& pos, long effect, long index);                       // 0x0064546F
    void DrawIcon(const CEnginePrimitivePrepareInfo& info, const C2DVector& position, float alpha, long index, long back, long icon,
                  bool special);                                                             // 0x00645292
#endif
protected:
    unsigned long ChargingSoundID;
    long ChargingButtonIndex;
    float ChargingButtonTime;
    bool Charging;
    bool FullyCharged;
    float FullyChargedTime;
    EXboxControllerButton FlashButton;
    CFadeInFadeOutBase FlashFade;
    CEnginePrimitiveHandle ChargeUpPrimitiveHandle;
    std::vector<CEnginePrimitiveHandle> SpecialPrimitiveHandles;
    std::vector<CEnginePrimitiveHandle> QuickAccessSpellCrossHandles;
    std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> > Effects;
    std::vector<C2DCoordI> EffectPositions;
};
}
FABLE_STATIC_ASSERT_AT(35, sizeof(NPlayerGui::CDrawQuickAccessIcons) == 0x94);
#endif
