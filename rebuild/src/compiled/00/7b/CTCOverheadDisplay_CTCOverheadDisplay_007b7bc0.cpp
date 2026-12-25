// CTCOverheadDisplay::CTCOverheadDisplay(CThing* parent) -- overhead-display component: CTCBase(parent), three empty damage/repair/renown value lists, a null def pointer and no primitive handles
// Leaf: ??0CTCOverheadDisplay@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCOverheadDisplay@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B7BC0, length 98 bytes (+ int3 padding).
// Label correction: the catalog's "CTCDHeroSuit::CTCDHeroSuit" is propagated and wrong: the vtable stored, 0x0126DA94, is
// CTCOverheadDisplay's (rtti-vtables.tsv), and the stores fit Ego_r.pdb CTCOverheadDisplay with retail 4-byte lists.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, malloc @ 0x00BFEA0E (x3, one 0x10-byte sentinel node per list).
// Layout (retail): DamageValues +0xC, RepairValues +0x10, RenownValues +0x14 (single-pointer STLport list<pair<long,float> >),
// PDef +0x18 (CDefPointer<COverheadDisplayDef>), PrimitiveHandles +0x1C (12-byte vector).
// Shape: as the landed CTCTrophy ctor (0x006DDAE0): each inline list ctor nulls its head before malloc and links the node
// to itself before storing it; the three malloc pushes are popped together; one edi zero register; the vector is the STLport
// _Vector_base + alloc-proxy model (it places the `add esp,0Ch` before the last zero store).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCOVERHEADDISPLAY_DTOR_DECL   // a call in the deleting destructor 0x007B8090
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCOverheadDisplay.h"

CTCOverheadDisplay::CTCOverheadDisplay(CThing& parent)
    : CTCBase(parent)
{
}
