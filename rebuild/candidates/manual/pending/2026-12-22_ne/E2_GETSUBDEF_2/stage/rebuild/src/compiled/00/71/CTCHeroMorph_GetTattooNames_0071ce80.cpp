// CTCHeroMorph::GetTattooNames(std::vector<CWideString>&) const -- appends the display name (inventory-item description text) of every tattoo the hero wears
// Leaf: ?GetTattooNames@CTCHeroMorph@@QAEXAAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
// Naming wave 27 (family acc, DECISIONS_W26 D5): GetTattooNames is non-const in both PDBs (QAE). Was const (QBE).
// Naming wave 26 (family vws): the vector is STLport 4.6 std::vector<CWideString, allocator<CWideString> >; its grow-insert 0x00412330
//   is the protected ?_M_insert_overflow@?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@IAEXPAVCWideString@@ABV3@ABU__false_type@2@I_N@Z
//   (size_type unsigned int; c691 queue). Was CWideStringVector::_M_insert_overflow(..., const __false_type&, unsigned long, bool).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071CE80, 238 bytes (+ int3 padding), `ret 4`.
// Callees: CDefClassBase::GetSubDef<CInventoryItemDef>(CDefPointer<const CInventoryItemDef>&) @ 0x005BADE1 (the
//          shared template's size body), NGameText::CDataBank::GetPTextEntry(ulong,
//          bool) const @ 0x009C9070 (on the main game component's text bank, +0x14), NGameText::CTextEntry::GetText()
//          const @ 0x009C7A40, CWideString::CWideString(const CWideString&) @ 0x0099B720 (push_back's placement copy),
//          vector<CWideString>::_M_insert_overflow(pos, x, __false_type, n, atEnd) @ 0x00412330, ~CWideString
//          @ 0x0099B510; the defs' / entries' slot 1 on release. Global CMainGameComponent::Get() @ 0x013B86A0.
// Shape: per tattoo the item def is read once from the zeroed out slot into ebx (kept: the GetSubDef body is known),
// the group entry is a counted temporary in the frame (null-tested, released through the ref-count base's inline
// accessors and nulled), the text a CWideString in the dead `names` slot pushed with the STLport inline push_back
// (null-checked placement copy and `add [edi+4],4`, else _M_insert_overflow with the `__false_type` tag); the item
// def is released without a null test.
// Layout: retail CTCHeroMorph Tattoos vector<CDefPointer<const CThingBaseDef>> at +0x1C (PDB +0x2C); CInventoryItemDef
// ItemDescription +0x34.
// ED2 2026-12-23: on the shared headers (was: local stand-in classes and stand-in template bodies).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CINVENTORYITEMDEF_STATGETTYPENAME
#define FABLE_RETAIL_CINVENTORYITEMDEF_TYPENAME_INLINE
#define FABLE_RETAIL_CDEFPOINTER_CINVENTORYITEMDEF_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CINVENTORYITEMDEF_SIZE_BODY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_CTCHEROMORPH_TATTOONAMES
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCHeroMorph.h"

void CTCHeroMorph::GetTattooNames(std::vector<CWideString>& names)
{
    for (unsigned long i = 0; i < Tattoos.size(); ++i) {
        CDefPointer<const CInventoryItemDef> item;
        Tattoos[i]->GetSubDef(&item);
        CIVCountedPointer<const NGameText::CTextEntry> entry =
            CMainGameComponent::Get()->GetTextBank().GetPTextEntry(item->ItemDescription, true);
        if (!entry.IsNull()) {
            CWideString text = entry->GetText();
            names.push_back(text);
        }
    }
}
