// NPlayerGui::CStatBar::DrawStatBoxWithText(const CEnginePrimitivePrepareInfo& info, std::vector<CEnginePrimitiveHandle>& handles, const C2DVector& pos, long graphic, const CWideString& text, long value, unsigned char alpha, bool rightAlign) -- draw a stat box, then its text at the money-text offset (right-aligned to the screen edge when asked)
// Leaf: ?DrawStatBoxWithText@CStatBar@NPlayerGui@@SIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@ABVC2DVector@@JABVCWideString@@JE_N@Z
// Naming wave 18: PDisplayManager is GPDisplayManager (?GPDisplayManager@@3PAVCDisplayManager@@A); ChatGPT pass 10 audit, raw Ego_r public.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00646A46, 204 bytes, `ret 18h` (static __fastcall: info in ecx, handles in
// edx, six stack arguments). Size-optimised NPlayerGui TU (frame pointer, `leave`).
// Identity: Ego_r.pdb `?DrawStatBoxWithText@CStatBar@NPlayerGui@@SIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@
// VCEnginePrimitiveHandle@@...@std@@ABVC2DVector@@JABVCWideString@@JE_N@Z`.
// Callees: the static CStatBar::DrawStatBox 0x00645853 (__fastcall, info/handles passed through in ecx/edx; the landed
// 0x00645CE9 declaration), PeekGuiDef 0x00438570, GFACoordToVCoord(const C2DVector&, C2DVector&) 0x009E21D0 (__fastcall),
// CDisplayManager::GetRenderTargetDimensions 0x009BEDC0 (display 0x013B8390), GFAXToVX(float) 0x009E1DA0,
// CFontBank::GetVStringWidth 0x0043E4D0, CFontBank::Preload (virtual slot 4, +0x10; result dropped), CGameUI::Draw2DText
// 0x00438010 (game UI 0x013B8790; the landed DrawChangeText 0x00645F2E declaration).
// Layout: CGameUI Font +0x138 (the landed DrawStatBox model); CPlayerGuiDef MoneyTextOffset at +0x4AC (Ego_r.pdb +0x4DC,
// twelve PDB vectors 4 bytes wider before it); CRGBColour is the B, G, R, A byte record (constructor r, g, b, a).
// Shape: the font is read before PeekGuiDef; the actual-screen text position is a NAMED local built with the (x, y)
// constructor as `offset + pos` per coordinate (Y first, right to left; a temporary would share the later dimensions
// slot and the inline operator+ computes X first), converted into a second named local; the right-align arithmetic parks
// a partial in the dead `rightAlign` slot, the white colour temporary reuses that slot.
// NFB8 (run statbar): the class is the shared engine/NPlayerGui_CStatBar.h (opt-in FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW declares this
//   member and the protected static DrawStatBox overload 0x00645853 under their Ego_r.pdb / FableWin.pdb spellings), on the shared
//   CPlayerGuiDef / C2DVector / CRGBColour / CFontBank / CDisplayManager; was a local CStatBar with a local std::vector.
#pragma optimize("s", on)
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_VSTRINGWIDTH
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CFontBank.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/NPlayerGui_CStatBar.h"
extern CDisplayManager* GPDisplayManager;                              // 0x013B8390

void FABLE_FASTCALL GFACoordToVCoord(const C2DVector& in, C2DVector& out);  // 0x009E21D0
float FABLE_FASTCALL GFAXToVX(float x);                                     // 0x009E1DA0

struct CGameUI {
    unsigned char _pad[0x138];
    CFontBank*    Font;                                                 // +0x138
    void Draw2DText(const C2DVector& pos, const CWideString& text, CFontBank* font, const CRGBColour& colour,
                    float scale, EEngine2DLayer layer, bool flag);      // 0x00438010
};
extern CGameUI* g_pGameUI;                                              // 0x013B8790

void FABLE_FASTCALL NPlayerGui::CStatBar::DrawStatBoxWithText(const CEnginePrimitivePrepareInfo& info,
    std::vector<CEnginePrimitiveHandle>& handles, const C2DVector& pos, long graphic, const CWideString& text, long value,
    unsigned char alpha, bool rightAlign)
{
    DrawStatBox(info, handles, pos, graphic, text, value, alpha, rightAlign, false, true);
    CFontBank* font = g_pGameUI->Font;
    const CPlayerGuiDef& def = CPlayerGui::PeekGuiDef();
    C2DVector screenPos(def.MoneyTextOffset.X + pos.X, def.MoneyTextOffset.Y + pos.Y);
    C2DVector textPos;
    GFACoordToVCoord(screenPos, textPos);
    if (rightAlign)
        textPos.X = GFAXToVX((float)GPDisplayManager->GetRenderTargetDimensions().X) - textPos.X
                  - font->GetVStringWidth(text);
    font->Preload(text, false);
    g_pGameUI->Draw2DText(textPos, text, font, CRGBColour(255, 255, 255, 255), 1.0f, ENGINE_2D_LAYER_0, false);
}
