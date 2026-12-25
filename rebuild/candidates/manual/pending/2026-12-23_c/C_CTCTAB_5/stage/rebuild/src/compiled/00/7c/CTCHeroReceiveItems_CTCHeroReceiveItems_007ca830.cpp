// CTCHeroReceiveItems::CTCHeroReceiveItems(CThing& thing) -- CTCBase(thing), an empty item list and picked-up vector, cleared pointers and flags, a full-size timer of 1, null primitive handles; then joins the global update list
// Leaf: ??0CTCHeroReceiveItems@@QAE@AAVCThing@@@Z
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CTCHeroReceiveItems@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCHeroReceiveItems@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007CA830, 167 bytes (`ret 4`); vtable 0x0126EBFC CTCHeroReceiveItems.
// Label: the catalog says CTCShotDefinitionBase::CTCShotDefinitionBase (propagated); the vtable store is CTCHeroReceiveItems'
// (rtti-vtables.tsv) and the members are its Ego_r.pdb members.
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800, malloc @ 0x00BFEA0E (the list's 0x14-byte sentinel node),
// CBaseIntelligentPointer ctor @ 0x00A01B10 (vtables 0x0125A858 CIntelligentPointer<CThingObject>, 0x01238C6C
// CIntelligentPointer<CThing>), CBaseClass ctor @ 0x0099A2D0 (CEnginePrimitiveHandle vtable 0x0122F598),
// CTCBase::AddToGlobalTCs @ 0x00686ED0.
// Layout (retail; the PDB's 12-byte list is the 4-byte STLport node pointer and the vector 12 bytes): Items +0x0c,
// PickedUpItems +0x10, PCurrentItem +0x1c, PersistCurrentItem..SendMessage +0x24..+0x28, PContainer +0x29 (odd offset in the
// PDB too: the intelligent-pointer class is 1-aligned), AmountThroughForAreaResize +0x34, FullSizeTimer +0x38, three C2DBoxF
// +0x3c, two CRightHandedSet +0x6c, ItemPrimitiveHandle +0x9c, BackgroundPrimitiveHandle +0xa4 (0xac bytes).
// Shape: the STLport list base zeroes its node then links a malloc'd sentinel to itself; the vector is the real
// _Vector_base + _STLP_alloc_proxy (its end-of-storage zero after the malloc's `add esp,4`); everything else in declaration
// order through the initialiser list; the global-update registration is the constructor body.
// Class: engine/CTCHeroReceiveItems.h, which declares every virtual function: the object now carries the whole class table 0x0126EBFC.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33   // the copy of ??_G of CIntelligentPointer<CThingObject> gets the size bytes of its home 0x0065D7BA (scaffolding, not retail)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCHERORECEIVEITEMS_PICKEDUPITEMS
#define FABLE_RETAIL_CTCHERORECEIVEITEMS_GLOBALUPDATE
#define FABLE_RETAIL_VT_CTCHERORECEIVEITEMS
#include "engine/CTCHeroReceiveItems.h"

CTCHeroReceiveItems::CTCHeroReceiveItems(CThing& thing)
    : CTCBase(thing), PersistCurrentItem(false), ReceivingItems(false), DisplayingItems(false), ForceClear(false),
      SendMessageW(false), AmountThroughForAreaResize(0), FullSizeTimer(1)
{
    AddToGlobalTCs();
}
