// CAnimFilterAnyGroup::`scalar deleting destructor'(unsigned int) -- the deleting destructor in slot 2 of CAnimFilterAnyGroup's vftable 0x0127261C
// Leaf: ??_GCAnimFilterAnyGroup@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00834CD0, 31 bytes: test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],0122FFCCh ; je K ; push esi ; call operator delete ;
//   add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Identity: the only stored address of 0x00834CD0 is slot 2 of the vftable 0x0127261C, whose RTTI name is .?AVCAnimFilterAnyGroup@@ (rebuild/manifest/rtti-vtables.tsv).
//   Ego_r.pdb 0x0053C3D0 (31 bytes, thing_ai_creature.obj) and FableWin.pdb 0x01D76170 name the function. The row was landed as ??_GCAnimFilterBase, whose one retail copy is 0x0041CCE4.
// Shape: both destructors are empty and inline, so the body stores only the base's vftable 0x0122FFCC (as 0x00429A45 does for CAnimFilterNoGroup) and frees the object when bit 0 of the flag
//   is set (operator delete 0x00BFE9BC). Speed mode (`add esp,4`); the base's own copy 0x0041CCE4 is a size-mode one, hence the header's size opt-in.
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CAnimFilterAnyGroup.h"

// VC7.1 emits a class's vftable, and the deleting destructor in it, in every translation unit that constructs the object. This helper is that construction, nothing more.
namespace {
void* MakeOne()
{
    return new CAnimFilterAnyGroup;
}
}
