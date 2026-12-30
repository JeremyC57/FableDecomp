#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_H
// NPlayerGui::CDrawMeleeActionButtonEffects (new, NF239 2026-11-22): Ego_d.pdb TPI 0x3DF4F (field list 0x3DF4E): public base
// NPlayerGui::CDrawBase at 0; methods ctor (CPlayerGui&, vector<CDrawBase*>&), Update, Draw(const CEnginePrimitivePrepareInfo&),
// ClearEffects, virtual ClearPrimitivesIfNecessary, SetFlourishEffect(long); private members Effects (vector<CIntelligentPointer<
// NParticleEngine::CParticleEmitter> >) / FlashTimer / ComboLoadingIconTimer / FlourishCounter / FlourishEffect / PMeleeAbilityDef
// (CDefPointer<const CMeleeCombatAbilityDef>) at Ego_d 48 / 68 / 72 / 76 / 80 / 84. Retail offsets (CDrawBase retail 0x28, STLport
// vector 12 bytes): +0x28 / +0x34 / +0x38 / +0x3C / +0x40 / +0x44 (Ego_r layout less the two 16 -> 12-byte vectors; retail
// CPlayerGui::SetFlourishEffect 0x00437650 stores +0x40). SetFlourishEffect is inline: FableWin has an out-of-line
// ?SetFlourishEffect@CDrawMeleeActionButtonEffects@NPlayerGui@@QAEXJ@Z, Ego_r and retail none (the CPlayerGui wrapper stores in place).
// Only the members up to the accessors' needs are typed; PMeleeAbilityDef is declared when the retail def model is on.
#include "engine/NPlayerGui_CDrawBase.h"
#ifdef FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
class CMeleeCombatAbilityDef;
#endif
template<class T> class CIntelligentPointer;
namespace NParticleEngine { class CParticleEmitter; }
namespace NPlayerGui {
class CDrawMeleeActionButtonEffects : public CDrawBase {
public:
#ifdef FABLE_RETAIL_DRAW_MELEE_CTOR_PASS33
    virtual void ClearPrimitivesIfNecessary();
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_DRAW   // opt-in (account C, 2026-12-27, row 0x00646580): declaration only; public in Ego_r.pdb
    void Draw(const CEnginePrimitivePrepareInfo& info);   // 0x00646580
#endif
#ifdef FABLE_RETAIL_PLAYER_GUI_UNIT   // kit C_PGUI_1, row 0x0043A080: public in Ego_r.pdb and FableWin.pdb; declaration only
    void Update();                                                       // 0x0064BE45
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CLEAREFFECTS_DECL
    // Opt-in (row 0x00438230 CPlayerGui::ClearGui): ?ClearEffects@CDrawMeleeActionButtonEffects@NPlayerGui@@QAEXXZ, in all three PDBs. Declaration only.
    void ClearEffects();                                                 // 0x00645821
#endif
    void SetFlourishEffect(long effect) { FlourishEffect = effect; }
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24
    // HP24 opt-in: the ctor, Ego_r.pdb / FableWin.pdb ??0CDrawMeleeActionButtonEffects@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@
    // NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z, retail 0x00654258 (CPlayerGui::CPlayerGui 0x0043B570 calls it at 0x0043C24A). Declaration only.
    CDrawMeleeActionButtonEffects(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators);   // 0x00654258
#endif
private:
    std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> > Effects;   // +0x28
    long FlashTimer;                                                       // +0x34
    long ComboLoadingIconTimer;                                            // +0x38
    long FlourishCounter;                                                  // +0x3c
    long FlourishEffect;                                                   // +0x40
#ifdef FABLE_RETAIL_DEF_CLASS_BASE
    CDefPointer<const CMeleeCombatAbilityDef> PMeleeAbilityDef;            // +0x44
#endif
};
}
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24
// HP24 opt-in (2026-11-30; rows 0x004420D0 / 0x00443010 define it first): retail sizeof 0x48. CPlayerGui::CPlayerGui 0x0043B570 news
// 0x48 bytes (`push 48h ; call operator new` at 0x0043C232) for the ctor 0x00654258; Ego_r.pdb 80 less the two 16 -> 12-byte STLport
// vectors (CDrawBase::PrimitiveHandles, Effects). PMeleeAbilityDef (+0x44) is a member only on the retail def model.
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#error FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24 needs FABLE_RETAIL_DEF_CLASS_BASE (PMeleeAbilityDef +0x44)
#endif
FABLE_STATIC_ASSERT_AT(46, sizeof(NPlayerGui::CDrawMeleeActionButtonEffects) == 0x48);
#endif
#endif
