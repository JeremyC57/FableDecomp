// CItem::GetItemDescription() const -- the wide description text of a non-empty slot's item (the inventory def's text index at +0x34, looked up in the game text bank); the empty wide string for an empty slot or a def without text
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BD8A0, length 145 bytes.
// Callees: CItem::GetInventoryItemDef @ 0x005BD82E (counted def by value), NGameText::CDataBank::GetPGroupEntry(unsigned long,
// bool) @ 0x009C9070 on the bank at CMainGameComponent::Get()(0x013B86A0) +0x14 (CIVCountedPointer<const CGroupEntry> by value),
// CGroupEntry's text getter @ 0x009C7A40 (`return m_text;` at +0x28; manifest label "CBankFile::GetBankHandle" is
// propagated), CWideString::CWideString(const CWideString&) @ 0x0099B720 on the empty wide string 0x013BCA24.
// Model: engine/CItem.h; the counted temporaries and their inlined release (`mov ecx,eax ; add eax,4 ; dec [eax] ;
// cmp [eax],0`) exactly as the landed CItem::GetMaximumNumberOfItems 0x005BD931; both temporaries share the frame word
// [ebp-4]; the text bank is read into a local before the argument pushes. Pragmas: the CItem module's frame-pointer size TU.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): 0x013BCA24 is CWideString::NullString (?NullString@CWideString@@2V1@A, public static;
//   Ego_r.pdb + FableWin.pdb `dynamic initializer for 'CWideString::NullString'', initializer 0x01223DA0 landed by agentFAM09); was g_emptyWideString.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF419 (2026-11-25): no `#pragma optimize("y", off)`: this row's object is byte-identical without it (size mode keeps the
//   leaf's frame; T3 nf416 audit).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005bd8a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetItemDescription@CItem@NInventory@@QBE?AVCWideString@@XZ
// Flags: /Os
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_ITEM_DESCRIPTION_PASS33
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_NINVENTORY_CITEM_GETINVENTORYITEMDEF
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_NULLSTRING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/CInventoryItemDef.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"
#include "engine/NInventory_CTCInventoryBase.h"

CWideString NInventory::CItem::GetItemDescription() const
{
    if (NumberOfItems == 0)
        return CWideString::NullString;
    long index = GetInventoryItemDef()->ItemDescription;
    if (index > 0) {
        const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
        return bank.GetPTextEntry(index, true)->GetText();
    }
    return CWideString::NullString;
}
