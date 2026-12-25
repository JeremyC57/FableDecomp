// NUISystem::CScrollingViewport::CScrollingViewport(long def) -- the CViewport base (0x0054EA00 with the def), the three vtables of this class
//   (0x012468D4 at +0, 0x012468AC at +4, 0x012468A4 at +0x18: the primary and two secondary bases), the dwords +0x188 / +0x18c / +0x194 / +0x198 cleared
//   and the byte +0x190 set, then GetDataFromDef (0x0053ED40).
// Leaf: ??0CScrollingViewport@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0053F120, length 79 bytes.
// Callees: CViewport::CViewport @ 0x0054EA00, CScrollingViewport::GetDataFromDef @ 0x0053ED40. Vtables from rtti-vtables.tsv. Shape: `this` in esi, one
//   zero register, `ret 4`.
// TU: this function stands in the file of the destructor 0x0053E950 ??1CScrollingViewport@NUISystem@@UAE@XZ: the deleting destructor of the class, which
//   that unit also emits with its table, calls the destructor, so constructor and destructor must stand in one file. That file is included below with no
//   code of its own here (an Option S thin row).
#include "../src/compiled/00/53/NUISystemCScrollingViewport_CScrollingViewport_0053e950.cpp"
