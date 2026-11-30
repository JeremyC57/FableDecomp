#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWMINIMAP_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWMINIMAP_H
// NPlayerGui::CDrawMiniMap (HP24 2026-11-30, new header, add-only): the real members on CDrawBase. Ego_r.pdb CDrawMiniMap
// (struct_layouts_egor.tsv, 388 bytes, 22 fields: the 44-byte CDrawBase subobject, then MiniMap +44, Enabled / Active / OldActive /
// RegionChange / Alpha +264..+268, ScreenBox +272, FadeInOut / TextFadeInOut / ScreenPosFadeInOut +288 / +316 / +344, RegionExits +372).
// Retail is 0x160: CPlayerGui::CPlayerGui 0x0043B570 news 0x160 bytes for it (`push 160h ; call operator new` at 0x0043BE4E) before the
// ctor 0x0064E83F. CDrawBase is 0x28 and CMiniMapDisplay 0xC0 on STLport (vectors 12, list 4), so MiniMap +0x28, Enabled +0xE8 .. Alpha
// +0xEC, ScreenBox +0xF0, the three fades +0x100 / +0x11C / +0x138, RegionExits +0x154 (the generated retail layout in engine/CDrawMiniMap.h
// and the landed ~CDrawMiniMap 0x00443CF0: RegionExits' CCharString at element +0xC freed from +0x154, then ~CMiniMapDisplay 0x00442610 on
// +0x28, then CDrawBase's PrimitiveHandles at +0x1C).
// Names: Ego_r.pdb / FableWin.pdb ??0CDrawMiniMap@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@
// NPlayerGui@@@std@@@std@@@Z, ?ClearPrimitivesIfNecessary@CDrawMiniMap@NPlayerGui@@UAEXXZ and ?ClearPrimitives@CDrawMiniMap@NPlayerGui@@UAEXXZ
// (retail vftable 0x0125A634 slots 0 / 1: 0x00643DE5 / 0x00644660, rtti-vtables-full.tsv; CDrawBase declares the two virtuals in that
// order only under FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS, its default branch the other way round). No destructor is declared: retail
// 0x00443CF0 is the implicit one (no vptr store; CDrawBase has no virtual destructor).
// Update / Draw: Ego_r.pdb / FableWin.pdb ?Update@CDrawMiniMap@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z (0x0064401C) and
// ?Draw@CDrawMiniMap@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@_N@Z (0x00648820), declarations only. The members are protected, as in
// engine/CDrawMiniMap.h's FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26 class (the same class, same offsets), which this header does not
// replace: a TU uses one of the two (the _CLASS / _TYPED_PASS26 opt-ins of engine/CDrawMiniMap.h define NPlayerGui::CDrawMiniMap too).
// Needs FABLE_RETAIL_CMINIMAPDISPLAY (the real CMiniMapDisplay: virtual destructor, sizeof 0xC0) and, for CDrawBase::PrimitiveHandles'
// element type, FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES as the CDrawBase rows define it.
#ifndef FABLE_RETAIL_CMINIMAPDISPLAY
#error engine/NPlayerGui_CDrawMiniMap.h needs FABLE_RETAIL_CMINIMAPDISPLAY (CMiniMapDisplay MiniMap +0x28)
#endif
#if defined(FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_CLASS) || defined(FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26)
#error engine/NPlayerGui_CDrawMiniMap.h and engine/CDrawMiniMap.h's NPlayerGui::CDrawMiniMap opt-ins define the same class: use one
#endif
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CMiniMapDisplay.h"
#include "engine/C2DBoxF.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/C3DVector.h"
#include "fable_string.h"
class CEnginePrimitivePrepareInfo;
namespace NPlayerGui {
class CDrawMiniMap : public CDrawBase {
public:
    CDrawMiniMap(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators);   // 0x0064E83F
    virtual void ClearPrimitivesIfNecessary();                           // 0x00643DE5 (retail slot 0)
    virtual void ClearPrimitives();                                      // 0x00644660 (retail slot 1)
    void Update(const CEnginePrimitivePrepareInfo& interpolation);       // 0x0064401C
    void Draw(const CEnginePrimitivePrepareInfo& interpolation, bool drawing_hud);   // 0x00648820
protected:
    CMiniMapDisplay MiniMap;                                             // +0x28
    bool Enabled;                                                        // +0xe8
    bool Active;                                                         // +0xe9
    bool OldActive;                                                      // +0xea
    bool RegionChange;                                                   // +0xeb
    unsigned char Alpha;                                                 // +0xec
    C2DBoxF ScreenBox;                                                   // +0xf0
    CFadeInFadeOutBase FadeInOut;                                        // +0x100
    CFadeInFadeOutBase TextFadeInOut;                                    // +0x11c
    CFadeInFadeOutBase ScreenPosFadeInOut;                               // +0x138
    std::vector<std::pair<C3DVector, CCharString> > RegionExits;         // +0x154
};
}
FABLE_STATIC_ASSERT(sizeof(NPlayerGui::CDrawMiniMap) == 0x160);
#endif
