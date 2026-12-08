// CEntryListOwner_004ad8d0::`scalar deleting destructor'(unsigned int) -- non-virtual: the set<long> at +0x2c destroyed (STLport tree clear: erase from the root, re-link the header, zero the count; then the header node freed), then the flag-tested operator delete
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AD8D0, length 89 bytes.
// Callees: std::_Rb_tree<long,...>::_M_erase 0x004A9CB0 (the set<long> tree's recursive erase; the manifest label "LTextTreeWalkThrough::BuildTreeArray" was
//   propagated), free @ 0x00BFEA14, operator delete @ 0x00BFE9BC.
// Shape: VC7.1 emits a non-virtual scalar deleting destructor for a non-polymorphic class with a non-trivial destructor when a translation unit deletes it (no
// vtable store); the set address is formed with `lea esi,[edi+2Ch]` before the count test. The chunk label "CEngineScreenEffectOutlineGlow::FinishWithDynamicTextures"
// is propagated; the class is named by address.
// Binder port (run erase, 2026-12-08): the member at +0x2c is the shared STLport std::set<long> of stlport/fable_map.h (the body is the inline STLport
//   ~_Rb_tree: clear() then the header freed), so the erase call binds 0x004A9CB0 by its STLport spelling (was the made-up
//   ?EraseFrom@CRetailEntryList_004ad8d0@@QAEXPAUSEntryNode_004ad8d0@@@Z on a row-local list model). The owner class is still not identified.
#include "stlport/fable_map.h"

struct CEntryListOwner_004ad8d0 {
    unsigned char  _pad[0x2c];
    std::set<long> m_entries;                     // +0x2c
    ~CEntryListOwner_004ad8d0() { }
};

// The delete-expression that makes the compiler emit the scalar deleting destructor.
void Destroy_CEntryListOwner_004ad8d0(CEntryListOwner_004ad8d0* object)
{
    delete object;
}
