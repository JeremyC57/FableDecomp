// Faithful VC7.1 reconstruction of the _Dest_val destroy helper at 004e74f8.
// Leaf: ?_Dest_val_CSymbolInfo___@@YIXPAUPairType@@@Z
// Plan phase 3 (2026-11-04): the Leaf was `CSymbolInfo>_>`, the tail of this row's old display name std::_Dest_val<..CSymbolMap::CSymbolInfo>_> (renamed 2026-10-24); it named no symbol, so recheck graded the largest function (a 30/48-byte ??_G) and reported DIFFER. It now names the 27-byte stand-in helper the bytes were landed on.
// Disasm:
//   push esi; mov esi,ecx
//   lea ecx,[esi+0x24]; call 0x4b8940     ; dtor of member at +0x24
//   lea ecx,[esi+0x0c]; call 0x4e34ec     ; dtor of member at +0x0c
//   mov ecx,esi; pop esi; jmp 0x686830    ; tail-call dtor of head at +0
//
// This is _Dest_val<allocator<pair<CCharString,CSymbolInfo>>, pair<...>>:
// it destroys the pointed-to pair in place. The compiler inlined the pair's
// second member (CSymbolInfo, members at +0x0c and +0x24) and tail-calls the
// CCharString dtor of the first member at +0x0.

// B_LISTSWAP_1 (2026-12-22): TailObj is the shared STLport list. The object is a CTCCarrying: the only caller is its scalar deleting destructor 0x004E74DC,
//   and Ego_r.pdb has CarrySlots at +0x0C and ThingsInPrimarySlots (list<CIntelligentPointer<CThing> >) as the last member, retail +0x24. The pair
//   model above is older and wrong; the function's own name and the other two members are left for a kit of their own.
//   Size-mode like its neighbours 0x004E748A and 0x004E74DC: the call to ~_List_base comes from expanding ~list in that mode.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // speed-mode copies of ~list and ~_List_base, as in their homes (0x004B96F0, 0x004B8940)
#include "stlport/fable_containers.h"
#pragma optimize("s", on)   // the opt-in above ends in the command-line mode; this row and its end-of-TU copies are size-mode
class CThing;

struct HeadStr {          // CCharString-like head at +0x00
    char pad[0x0c];
    ~HeadStr();           // -> 0x686830 (tail-called)
};
struct MidObj {           // member at +0x0c
    char pad[0x18];
    ~MidObj();            // -> 0x4e34ec
};
typedef std::list<CIntelligentPointer<CThing> > TThingPointerList;   // member at +0x24; ~_List_base 0x004B8940

struct PairType {
    HeadStr first;        // +0x00
    MidObj  mid;          // +0x0c
    TThingPointerList tail;   // +0x24
};

// Free fastcall helper: ecx = pointer to the pair to destroy.
// Name carries the record leaf token (CSymbolInfo___) so the harness selects
// this symbol rather than the compiler's scalar-deleting-destructor thunks.
void __fastcall _Dest_val_CSymbolInfo___(PairType *self)
{
    self->tail.TThingPointerList::~TThingPointerList();   // +0x24  -> 0x4b8940
    self->mid.~MidObj();     // +0x0c  -> 0x4e34ec
    self->first.~HeadStr();  // +0x00  -> 0x686830 (tail-call)
}