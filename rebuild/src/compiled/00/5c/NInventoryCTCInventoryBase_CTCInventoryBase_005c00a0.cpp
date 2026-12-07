// NInventory::CTCInventoryBase::~CTCInventoryBase() -- unregister from the global TC list, then the members in reverse (confiscated items, the
//   two display-list vectors, the two serialised counted pointers, the def pointer, the categories, the components vector), then the CTCBase base
// Leaf: ??1CTCInventoryBase@NInventory@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C00A0, 129 bytes, thiscall; size-optimised TU (`#pragma optimize("s", on)`).
// Label correction: catalogued as CTCActionUseBuyOrSteal::~CTCActionUseBuyOrSteal (propagated); the vtable stored here, 0x01253DBC, is
//   NInventory::CTCInventoryBase (rtti-vtables.tsv), and the member layout is the PDB CTCInventoryBase. Name: Ego_r.pdb + FableWin.pdb.
// Callees: CTCBase::RemoveFromGlobalTCs 0x00686DF0 (dtor body), vector<NInventory::CItem>::~vector 0x005C1E30, CCountedPointer<vector<CCharString> >
//   ::ReleaseData 0x005C0563, CCountedPointer<vector<NInventory::CItem> >::ReleaseData 0x005C0511, vector<NInventory::CCategory>::~vector
//   0x005C2C1F, free 0x00BFEA14 (the two vector<long> and the vector<CComponent*> storage, expanded), CTCBase::~CTCBase 0x00686830 (tail jump).
// Shape: size TU markers (`and dword ptr [esi+68h],0` in the inline CDefPointer release, `pop ecx` after free); the pointer / long vectors'
//   destructors expand inline (STLport _Vector_base: null-tested free); the CItem / CCategory vectors' destructors are out-of-line COMDATs.
// Port (agent DEF44, 2026-12-07; T3 nf303, DEF40-43 NAME_FIXES 005c1e30): from a row-local stand-in layout (CPODVector, CItemVector,
//   CCategoryVector, a local CDefPointer / CInventoryDef / CTCBase) onto engine/NInventory_CTCInventoryBase.h's complete-method model (the
//   0x005BFB96 Copy macro set): every member typed through the shared header (Components / Categories / MenuDisplayList* / ConfiscatedItems
//   the STLport vectors, PDef the CDefPointer, SerialisedItems / SerialisedSelectedItems the CCountedPointers with ReleaseData out of line).
//   The two vector destructors are declared as explicit specializations (retail calls them). The made-up ??1CItemVector@@QAE@XZ and
//   ??1CCategoryVector@@QAE@XZ calls now bind the targets' selves (0x005C1E30, 0x005C2C1F respelt in this run). The TU emits the
//   NInventory::CTCInventoryBase vftable (0x01253DBC, 86 slots, vtmi OK with this run's 0x0057A233 respell) and its ??_G (0x005C2D16, EQ).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_MENUDISPLAYLISTS
#define FABLE_RETAIL_CTCINVENTORYBASE_SERIALISED_PASS27
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#include "fable_string.h"
#include "engine/NInventory_CTCInventoryBase.h"
namespace std {
template<> vector<NInventory::CItem>::~vector();
template<> vector<NInventory::CCategory>::~vector();
}
namespace NInventory {
CTCInventoryBase::~CTCInventoryBase()
{
    RemoveFromGlobalTCs();
}
}
