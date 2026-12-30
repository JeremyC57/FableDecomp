// CNavigationAreaUpdate::CSwitchableBlockage::CSwitchableBlockage(const CSwitchableBlockage& o) -- the blockage's implicit copy constructor (out of line): copy the 64-bit UniqueID, then copy-construct the line list (fresh sentinel + insert(begin(), o.begin(), o.end()))
// Leaf: ??0CSwitchableBlockage@CNavigationAreaUpdate@@QAE@ABV01@@Z
//
// Retail 0x005199E0, 79 bytes, thiscall `ret 4`.  Callees: 0x00BFEA0E malloc (the list's sentinel node; 0x18-byte
//   nodes = links + a 16-byte C2DLineF), 0x005152C0 list<C2DLineF>::_M_insert_dispatch(iterator pos, const_iterator
//   first, const_iterator last, const __false_type&) (`ret 10h`).
// Callers: the vector's push_back 0x0051C850 (landed), _M_insert_overflow 0x0051C1F0, 0x00509CC3 and 0x0051A805.
// Identity: Ego_r.pdb CNavigationAreaUpdate::CSwitchableBlockage {unsigned __int64 UniqueID +0; list<C2DLineF> LineList +8}
//   (C2DLineF = { C2DVector Point1, Point2 }, 16 bytes; +0xC padding), whose landed default constructor 0x005155F0 sits
//   in this TU. Earlier landed as the pair<unsigned __int64, list<C2DLineF> > copy of CNavQuadTree::CNavigationLayer's
//   CVectorMap -- that instance is the byte twin 0x00A825D0 in the CNavQuadTree TU; this TU's callers are the
//   SwitchableBlockages vector code (push_back 0x0051C850, _M_insert_overflow 0x0051C1F0, __uninitialized_copy
//   0x0051A810, and 0x00509A20's inlined push_back onto layer +0xC). No ICF in retail: two bodies, two symbols.
//   The class declares no copy constructor (FableWin.pdb lists only ??0CSwitchableBlockage@...@QAE@XZ and ??1), so
//   this is the compiler's implicit memberwise copy; the helper below makes VC7.1 write it.
// Shape: as 0x00517590 -- memberwise `UniqueID(o.UniqueID), LineList(o.LineList)` with the STLport list copy
//   constructor inline and _M_insert_dispatch<const_iterator> called, both the text of stlport/fable_containers.h, so the empty `__false_type()`
//   temporary overlays the dead argument slot (`lea edx,[esp+10h]`).
// Label: catalog "std_vector_from_vector" (propagated).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_LIST_COPY_CTOR
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CSwitchableBlockage CSwitchableBlockage;

// The compiler writes the implicit copy constructor where an object is copied; this helper is that place, nothing more (Fidelity: scaffolding, not retail).
namespace {
void CopyOne(void* where, const CSwitchableBlockage& other) { ::new (where) CSwitchableBlockage(other); }
}
