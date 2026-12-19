// NUISystem::CIME::Callback_DrawRect(int x1, int y1, int x2, int y2, unsigned long color) -- ImeUi rectangle hook: draw the
//   screen rectangle (bottom edge two pixels lower) as a virtual-screen box in the colour's RGB with the composition alpha
// Leaf: ?Callback_DrawRect@CIME@NUISystem@@SIXHHHHK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00404D50, 183 bytes, static __fastcall (x1 ecx, y1 edx, x2 / y2 / color on the stack, `ret 0Ch`).
// Identity: Ego_r.pdb + FableWin.pdb ?Callback_DrawRect@CIME@NUISystem@@SIXHHHHK@Z (public static; sibling of the landed
//   Callback_DrawFans 0x00404E10). The only reference is CIME::Initialise 0x00405650 (ImeUi DrawRect hook 0x0143CD64).
// Callees (PDB spellings, map agree_pdb): GFAXToVX 0x009E1DA0 / GFAYToVY 0x009E1DD0 (?GFAXToVX@@YIMM@Z, float on the stack),
//   GFGetSystemManager 0x009A4EC0 (CSystemManager::GetDisplayManager, PDisplayManager +0x60, then CDisplayManager::GetRenderManager,
//   PRenderManager +8: the shared engine headers) and
//   CRenderManager2D::Draw2DBox 0x009DE3F0 (?Draw2DBox@CRenderManager2D@@QAE_NABVC2DBoxF@@ABVCRGBColour@@K@Z; box, colour, flags 1).
// Shape (RELOCATION_MATCH): the four converted corners are the C2DBoxF(float,float,float,float) arguments (evaluated BRY, BRX, TLY,
//   TLX: retail's call order); the colour is built in an inner scope after the box (its slot then reuses y2's, as retail's frame of
//   0x1C does), G from one `>> 8` and R from a second, then the display manager is a named local
//   as in Callback_DrawFans (so +0x60 loads before the pushes and +8 between them).
//   New manifest row (missing-code round, kit MC3_CIME_1).
#define FABLE_RETAIL_CIME
#define FABLE_RETAIL_CIME_CALLBACKS
#define FABLE_RETAIL_CIME_CALLBACKS_HOOKS
#include "fable_ime.h"
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGER2D_LOADINGSCREEN
#define FABLE_RETAIL_C2DBOXF
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/C2DBoxF.h"
#include "engine/CRGBColour.h"
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"
float __fastcall GFAXToVX(float x);                // 0x009E1DA0
float __fastcall GFAYToVY(float y);                // 0x009E1DD0
extern unsigned char IMERenderAlpha;               // 0x013750B0
namespace NUISystem {
void FABLE_FASTCALL CIME::Callback_DrawRect(int x1, int y1, int x2, int y2, unsigned long color)
{
    C2DBoxF box(GFAXToVX((float)x1), GFAYToVY((float)y1), GFAXToVX((float)x2), GFAYToVY((float)(y2 + 2)));
    {
    unsigned long g = color >> 8;
    CRGBColour colour((unsigned char)(g >> 8), (unsigned char)g, (unsigned char)color, IMERenderAlpha);
    CDisplayManager* displayManager = GFGetSystemManager()->GetDisplayManager();
    displayManager->GetRenderManager().Draw2DBox(box, colour, 1);
    }
}
}
