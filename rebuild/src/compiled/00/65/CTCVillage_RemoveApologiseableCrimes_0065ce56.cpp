// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up _RbIncrement.
// nfb21 (DEF69, D-DEF64-5): the row-local CCrimeSet / SCrimeIterator / SRbNode models replaced by std::set<long> (stlport/fable_map.h), as the landed
//   sibling RemoveTimedoutCrimes 0x0065A7A9 (CTCVillage::PlayersCrimes is set<long>, Ego_r.pdb CTCVillage). Self unchanged; bytes unchanged.
#define FABLE_RETAIL_STLP_SET                     // STLport set begin() / end()
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#pragma optimize("s", on)
#include "stlport/fable_map.h"
// CTCVillage::RemoveApologiseableCrimes(long) -- walks the set of the player's crimes and removes each one that can be apologised for
// Leaf: ?RemoveApologiseableCrimes@CTCVillage@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065CE56, length 50 bytes (`ret 4`; the parameter is unused). The catalog
// name "IterateCrimesAndRemoveApologisable" is not a PDB name; the PDB has `?RemoveApologiseableCrimes@CTCVillage@@QAEXJ@Z`
// with this signature and a RemoveCrimeIfApologisable(long) callee.
// Callees: STLport _Rb_global<bool>::_M_increment(_Rb_tree_node_base*) @ 0x004292C0 (__cdecl, the successor in eax;
// manifest "CMemoryAllocatorVariableSize::GetNoAllocatedAreas" is propagated), CTCVillage::RemoveCrimeIfApologisable(long)
// @ 0x0065C1FC.
// Size TU (`pop ecx` after the increment call although its result is used): `optimize("s",on)`.
// Shape: a separate `next` iterator copied from `it` before the entry test (`mov ebx,esi`), advanced with the
// pre-increment before the call that may erase the node, then `it = next` at the bottom (`mov esi,ebx`); the value is
// read from the old node (esi+0x10); end() is cached in a local (edi). The `it++` post-increment form keeps `this` in
// ebx and the old node in ebp instead. The set is STLport's rb-tree: header node pointer at +0x64, begin = header->_M_left (+8).
// Layout: CTCVillage.h is the PDB layout (PlayersCrimes +0xDC); with the 4-byte retail lists it is +0x64. Local model.
class CTCVillage { public:
    void*         __vftable;                // +0x00
    unsigned char _pad_0x04[0x60];
    std::set<long> PlayersCrimes;           // +0x64 (retail STLport set<long>, 12 bytes)
    void RemoveCrimeIfApologisable(long crime);   // 0x0065C1FC
    void RemoveApologiseableCrimes(long unused);
};

void CTCVillage::RemoveApologiseableCrimes(long unused)
{
    std::set<long>::iterator last = PlayersCrimes.end();
    std::set<long>::iterator it = PlayersCrimes.begin();
    std::set<long>::iterator next = it;
    while (it._M_node != last._M_node) {    // the node words compared in place: this size-optimised TU must not emit its own operator!= copy (retail keeps the /O2 one, 0x0041C830; F-DEF64-5)
        ++next;
        RemoveCrimeIfApologisable(*it);
        it = next;
    }
}
