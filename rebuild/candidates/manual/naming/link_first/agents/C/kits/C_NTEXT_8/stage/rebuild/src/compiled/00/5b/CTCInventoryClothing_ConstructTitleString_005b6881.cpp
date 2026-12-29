// CTCInventoryClothing::ConstructTitleString(CWideString& title) -- appends "<localised TOTAL ARMOUR> <armour value>" to the title
// Leaf: ?ConstructTitleString@CTCInventoryClothing@@QAEXAAVCWideString@@@Z
// Naming wave 18: the global stand-in g_pEngineGlobals (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B6881, length 138 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0 on
// "TEXT_GUI_MENU_CLOTHING_TOTAL_ARMOUR" @ 0x01253A48, CDataBank::GetTextBySymbol @ 0x009C95E0 (engine globals
// @ 0x013B86A0 +0x14), CWideString::operator+= @ 0x0099B8D0, CWideString(const wchar_t*) @ 0x0099B6B0 on L" " @ 0x0122D820,
// ~CWideString @ 0x0099B510, GetCurrentTotalArmorValue() @ 0x005B4A95, GFIntToWideString(long) @ 0x00405F00 (__fastcall,
// hidden result in ecx, value in edx; manifest "CGuiControlNumber::SetSLongValue" is propagated).
// Shape: three `title += <temporary>` statements; the symbol is a named CCharString in its own block and the text bank a
// named local read AFTER it (retail loads the globals between the string constructor and the argument pushes); the looked-up
// text dies before the symbol; the two later temporaries share the [ebp-8] frame word.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: this row's object is byte-identical without it (size mode keeps the
//   leaf's frame; T3 nf416 audit).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_TOTALARMOUR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#include "engine/CTCInventoryClothing.h"
#include "engine/CTCInventoryStats.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CManager.h"
CWideString FABLE_FASTCALL GFIntToWideString(long value);          // 0x00405F00

void CTCInventoryClothing::ConstructTitleString(CWideString& title)
{
    {
        CCharString symbol("TEXT_GUI_MENU_CLOTHING_TOTAL_ARMOUR");
        const NGameText::CDataBank& textBank = CMainGameComponent::Get()->GetTextBank();
        title += textBank.GetTextBySymbol(symbol);
    }
    title += CWideString(L" ");
    title += GFIntToWideString(GetCurrentTotalArmorValue());
}
