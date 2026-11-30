#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAW2DTEXT_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAW2DTEXT_H
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitive2DText.h"

class CEnginePrimitivePrepareInfo;
class C2DVector;
class CFontBank;
namespace NPlayerGui {

// HP22 (2026-11-30, new header, add-only): Ego_r.pdb CDraw2DText (struct_layouts_egor.tsv, 56 bytes: the 44-byte CDrawBase subobject, then
// TextPrimitives, list<CEnginePrimitive2DText>, +44). Retail is 0x2C (the landed CPlayerGui::CPlayerGui 0x0043B570 news 0x2C bytes for it):
// CDrawBase is 0x28 and the STLport list is the one sentinel-node pointer (0x0C in the PDB), so TextPrimitives +0x28 (the landed
// ~CDraw2DText 0x00443140 clears and frees the list at +0x28). Ctor, Draw, AddText, ClearPrimitivesIfNecessary: Ego_r.pdb / FableWin.pdb
// names; ClearPrimitivesIfNecessary is virtual (`UAE` in both) and is slot 0 of the class's vftable 0x0125A5D0 (rtti-vtables-full.tsv).
class CDraw2DText : public CDrawBase {
public:
    CDraw2DText(CPlayerGui&, std::vector<CDrawBase*>&);                  // 0x0064DA8A
    void Draw(const CEnginePrimitivePrepareInfo& info);                  // 0x006541D1
    void AddText(const C2DVector& pos, const CWideString& text, const CFontBank& font, const CRGBColour& colour, float scale,
                 EEngine2DLayer layer, bool);                            // 0x0064B6DA
    virtual void ClearPrimitivesIfNecessary();                           // 0x00646567
private:
    std::list<CEnginePrimitive2DText> TextPrimitives;
};
}

FABLE_STATIC_ASSERT(sizeof(NPlayerGui::CDraw2DText) == 0x2c);
#endif
