// PKCCustomDrivers::`scalar deleting destructor'(unsigned int flags) -- ~PKCCustomDrivers, then operator delete when bit 0 is set; returns this
// Leaf: ??_GPKCCustomDrivers@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C097F0, 30 bytes, `ret 4`; no caller (the pick-any copy CSoundSystem's `delete CustomDrivers` emits;
//   0x00C09380 expands it). Was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@... on a stand-in class.
// Name: PKCCustomDrivers is a best guess (no PDB / RTTI / SDK / string name; libpk PKC<Name> style; rebuild/oracles/descriptive_names.tsv);
//   the LHA::CCustomDrivers interface and the override signatures are PDB-backed. Was the placeholder CVtable012b2ab0 (pass 34 r02).
// Text: the Codex pass 33 respell unit (read as data), class respelt from the placeholder.
// Flags: /O2 /Oy /W3 /EHsc
#include "libpk/PKCCustomDrivers.h"

// Fidelity: scaffolding, not retail. Request the compiler-generated deleting
// destructor through the same typed delete expression as CSoundSystem.
namespace {
    template<class T> void Release(T* instance) { delete instance; }
    template void Release(PKCCustomDrivers*);
}
