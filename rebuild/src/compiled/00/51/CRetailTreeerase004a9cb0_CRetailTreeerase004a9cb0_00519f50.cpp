// CRetailTree_erase004a9cb0::~CRetailTree_erase004a9cb0() -- a byte-identical copy of the STLport set<long> tree destructor (clear() erases every node through _M_erase and re-links the header, then the base frees the header node)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00519F50, oracle length 66 bytes, thiscall plain `ret`, /O2.
// Identity: not proven. The body is byte-identical to the set<long> tree destructor 0x004AC140 (and to ~CMapDesc 0x00517850); retail has
//   no ICF, so this is another instance (another class whose only member is a set<long>, or an implicit ~set<long>), but nothing in retail
//   calls or references it (no E8/E9 site, no data reference), so the owner is not identified (FLAGS: the made-up self stays, shared with
//   the other unreferenced copy 0x004AC8A0 / 0x00519F50).
// Binder port (run erase, 2026-12-08): the tree is now the shared STLport set<long> tree of stlport/fable_map.h, so the erase call binds
//   std::_Rb_tree<long,...>::_M_erase 0x004A9CB0 by its STLport spelling (was the made-up ?Erase@CRetailTree_erase004a9cb0@@QAEXPAUnode@1@@Z).
// Callees: std::_Rb_tree<long,...>::_M_erase 0x004A9CB0, free 0x00BFEA14.
#include "stlport/fable_map.h"

struct CRetailTree_erase004a9cb0 : std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> > {
    ~CRetailTree_erase004a9cb0();
};

CRetailTree_erase004a9cb0::~CRetailTree_erase004a9cb0()
{
}
