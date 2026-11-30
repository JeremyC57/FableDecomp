#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWDAMAGE_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWDAMAGE_H
// NPlayerGui::CDrawDamage (new, chunk 2043): Ego_r.pdb CDrawDamage, 56 bytes (struct_layouts_egor.tsv): the CDrawBase part (PDB 44,
// retail 0x28: its handle vector is STLport's 12 bytes) and DamageValues, list<NPlayerGui::CDrawDamage::SDamageValue> (PDB +44,
// retail +0x28: `mov eax,[esi+28h] ; cmp [eax],eax`, Draw 0x0064ED5D; the landed Update 0x00644CE2 / AddDamageChange 0x006472B2).
// SDamageValue: Ego_r.pdb Duration (long) +0, Change (float) +4, Hero (bool) +8, 12 bytes; FableWin.pdb
// ??0SDamageValue@CDrawDamage@NPlayerGui@@QAE@JM_N@Z (inline constructor). Members: Ego_r.pdb / FableWin.pdb
// ??0CDrawDamage@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@..@std@@@Z (0x0064D3DA),
// ?Update@CDrawDamage@NPlayerGui@@QAEXXZ (0x00644CE2), ?AddDamageChange@CDrawDamage@NPlayerGui@@QAEXM_N@Z (0x006472B2),
// ?Draw@CDrawDamage@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z (0x0064ED4F). The vtable 0x0125A5A4 holds CDrawBase's
// two virtuals only (0x00644627, 0x00442760).
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NPlayerGui_CDrawBase.h"
class CEnginePrimitivePrepareInfo;
namespace NPlayerGui {
class CDrawDamage : public CDrawBase {
public:
    class SDamageValue {
    public:
        SDamageValue(long duration, float change, bool hero) : Duration(duration), Change(change), Hero(hero) { }
        long Duration;                                                   // +0x00
        float Change;                                                    // +0x04
        bool Hero;                                                       // +0x08
    };
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWDAMAGE_HP27_DECLS
    // Retail opt-in (HP27, row 0x0043B570 CPlayerGui::CPlayerGui): Ego_r.pdb / FableWin.pdb
    // ??0CDrawDamage@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
    // (out of line at 0x0064D3DA). Declaration only; no layout change.
    CDrawDamage(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators);   // 0x0064D3DA
#endif
    void Update();                                                       // 0x00644CE2
    void AddDamageChange(float change, bool hero);                       // 0x006472B2
    void Draw(const CEnginePrimitivePrepareInfo& info);                  // 0x0064ED4F
protected:
    std::list<SDamageValue> DamageValues;                                // +0x28
};
}
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWDAMAGE_HP27_LIST_BASE_DTOR_DECL
// Retail opt-in (HP27, row 0x0043B570; RHP26-3): retail calls DamageValues' list base destructor out of line (`lea ecx,[ebx+28h] ;
// call 0x0043FCF0` in CCountedPointer<CDrawDamage>::DeleteData 0x00443840 and ??_GCDrawDamage 0x00442D50). Declared only (RHP23-2's
// form): the includer references the landed owner row 0x0043FCF0 (its explicit instantiation of the shared STLport body, the same
// symbol) and emits no copy of its own.
namespace std { template<> _List_base<NPlayerGui::CDrawDamage::SDamageValue, allocator<NPlayerGui::CDrawDamage::SDamageValue> >::~_List_base(); }   // 0x0043FCF0
#endif
FABLE_STATIC_ASSERT_AT(33, sizeof(NPlayerGui::CDrawDamage) == 0x2c);
#endif
