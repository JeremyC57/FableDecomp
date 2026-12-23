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
//   this is the compiler's implicit memberwise copy; it is written out here so VC7.1 emits it as a function.
// Shape: as 0x00517590 -- memberwise `UniqueID(o.UniqueID), LineList(o.LineList)` with the STLport list copy
//   constructor inline and a same-TU __declspec(noinline) _M_insert_dispatch body, so the empty `__false_type()`
//   temporary overlays the dead argument slot (`lea edx,[esp+10h]`).
// Label: catalog "std_vector_from_vector" (propagated).
// Unit: this file is also the source of the thin row 0x0051A880 (__uninitialized_fill_n over CSwitchableBlockage), which expands this constructor.
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_NOINLINE   // 0x005152C0 stays a call, body visible
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

class CNavigationAreaUpdate {
public:
    class CSwitchableBlockage {                     // Ego_r.pdb (retail 0x10 bytes)
    public:
        ~CSwitchableBlockage() {}
        unsigned __int64     UniqueID;              // +0x00
        std::list<C2DLineF>  LineList;              // +0x08
        CSwitchableBlockage(const CSwitchableBlockage& o);   // the implicit copy, written out
    };
};

CNavigationAreaUpdate::CSwitchableBlockage::CSwitchableBlockage(const CSwitchableBlockage& o)
    : UniqueID(o.UniqueID), LineList(o.LineList)
{
}
template CNavigationAreaUpdate::CSwitchableBlockage* __fastcall std::__uninitialized_fill_n(CNavigationAreaUpdate::CSwitchableBlockage*, unsigned int,
    const CNavigationAreaUpdate::CSwitchableBlockage&, const std::__false_type&);   // 0x0051A880
