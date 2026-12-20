// CRegionSnapshot::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when bit 0 of the flags is set; returns this
// Leaf: ??_GCRegionSnapshot@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C36B70, 28 bytes (`push esi ; mov esi,ecx ; call ~CRegionSnapshot ; test byte ptr [esp+8],1 ; je ; push esi ;
//   call operator delete ; add esp,4 ; mov eax,esi ; pop esi ; ret 4`). No vftable slot and no code or data reference reaches it in Fable.exe.
// Names (CX1 CX1_GDEL_1, link-first group 1; coordinator ruling for unreferenced deleting destructors: the `delete p` form, the class
//   proven from the destructor it calls): it calls 0x00C463A0 ??1CRegionSnapshot@@QAE@XZ (non-virtual, landed), so this is that class's compiler-generated
//   scalar deleting destructor. Descriptive (libpk; descriptive_names line). Was the free stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor.
// Model: libpk/CGridCursor.h.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"
namespace {   // Fidelity: scaffolding, not retail (`delete` of a CRegionSnapshot emits its scalar deleting destructor COMDAT; never called)
void DeleteRegionSnapshot(CRegionSnapshot* snapshot) { delete snapshot; }
}
