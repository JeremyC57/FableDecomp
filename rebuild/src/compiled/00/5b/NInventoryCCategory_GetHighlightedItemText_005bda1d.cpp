// NInventory::CCategory::GetHighlightedItemText(const CGameDefinitionManager&) const -- the highlighted item's description; when that is empty, the TXT_OBJT_EMPTY game text (looked up by its tag) through the owning inventory, if the tag exists
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe @ 0x005BDA1D, 168 bytes, __fastcall `ret 8` (hidden CWideString result + the unused definition
// manager). Ego_r.pdb `?GetHighlightedItemText@CCategory@NInventory@@QBE?AVCWideString@@ABVCGameDefinitionManager@@@Z`.
// Callees: NInventory::CItem::GetItemDescription() const @ 0x005BD8A0 (hidden result), wcscmp @ 0x00BFE94C (import),
// the STLport `operator==(const wstring&, const wchar_t*)` @ 0x00404280 (cdecl bool), CCharString(const char*, long)
// @ 0x0099EBF0, CCharString::GetCRC() const's out-of-line copy @ 0x00404310, NGameText::NGameText::CDataBank::LookupValue(unsigned
// long) const @ 0x009CC410 on CMainGameComponent::Get() (0x013B86A0)->TextBank (+0x14), ~CCharString @ 0x0099EAE0,
// CTCInventoryBase::GetInventoryText(long) @ 0x005BD273 on PInventory (+0x18, straight into the result),
// CWideString(const CWideString&) @ 0x0099B720, ~CWideString @ 0x0099B510. Literals: L"" 0x0122D70C,
// "TXT_OBJT_EMPTY" 0x01253CB8.
// Layout: retail CCategory 0x2C bytes (ItemsInCategory begin +0x08, PInventory +0x18, HighlightedItemIndex +0x24);
// CItem 0x14 bytes (engine/CItem.h).
// Shape: frame-pointer size TU; CWideString's inline `== L""` is written as two separate tests in the caller that `goto`
// the empty arm (the landed CWorldMap::SetAsUsingWAD form): no data block -> wcscmp(L"", L"") (the literal loaded once
// into eax and pushed twice), else the out-of-line wstring compare; a forced-inline operator== materialises the wcscmp
// bool (170v168), a plain inline one stays a call (140v168). The bank is read into edi before the symbol temporary;
// GetCRC is called out of line on that explicit temporary (its constructor's eax); the tag is a signed `> 0` (`jle`).
// Label: the catalog's NParticleMorphs_GetDisplayText is this method.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: this row's object is byte-identical without it (size mode keeps the
//   leaf's frame; T3 nf416 audit).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF47 (round 7): 0x009CC410 is Ego_r.pdb 0x00B1A5C0 / FableWin.pdb 0x02F978C0 ?FindIndexBySymbolCRC@CBankFile@@QBEKK@Z, called on the
//   game text bank (NGameText::CDataBank : CBankFile); was the made-up NGameText::CDataBank::LookupValue (in neither PDB). Its CBankFile base comes from engine/CBankFile.h; the row's own CDataBank model otherwise stays.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005bda1d (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetHighlightedItemText@CCategory@NInventory@@QBE?AVCWideString@@ABVCGameDefinitionManager@@@Z
// Flags: /Os
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_ITEM_DESCRIPTION_PASS33
#define FABLE_RETAIL_HIGHLIGHTED_ITEM_PASS33
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ
#include "fable_string.h"
class CGameDefinitionManager;
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"
#include "engine/NInventory_CTCInventoryBase.h"

CWideString NInventory::CCategory::GetHighlightedItemText(const CGameDefinitionManager&) const
{
    CWideString text = ItemsInCategory[HighlightedItemIndex].GetItemDescription();
    if (text == L"") {
        const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
        long index = bank.FindIndexBySymbolCRC(CCharString("TXT_OBJT_EMPTY").GetCRC());
        if (index > 0)
            return PInventory->GetInventoryText(index);
    }
    return text;
}
