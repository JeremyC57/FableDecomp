// CAnimComponentStrikeSpeedMultiplier::`scalar deleting destructor'(unsigned int) -- the compiler-generated destructor (the inline CIVCountedPointeeBase destructor's vtable store) and the flag-tested operator delete
// Leaf: ??_GCAnimComponentStrikeSpeedMultiplier@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E0010, oracle length 31 bytes.
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CIVCountedPointeeBase::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Identity: slot 0 of ??_7CAnimComponentStrikeSpeedMultiplier@@6B@ 0x01255800 (RTTI .?AVCAnimComponentStrikeSpeedMultiplier@@); FableWin.pdb
//   ??_GCAnimComponentStrikeSpeedMultiplier@@UAEPAXI@Z (one PDB set). The class has no user destructor, so the body is the inline
//   `virtual ~CIVCountedPointeeBase() { }` (store of 0x012354D0) and the conditional operator delete 0x00BFE9BC; retail has no
//   identical-code folding, so this address is this class's own copy (the CIVCountedPointeeBase copy is 0x004664E0).
// wfn3 (2026-12-01): was landed as ??_GCIVCountedPointeeBase@@UAEPAXI@Z on a row-local one-class model (T3 route4-identity).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentStrikeSpeedMultiplier.h"

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
void* MakeOne_005e0010()
{
    return new CAnimComponentStrikeSpeedMultiplier;
}
