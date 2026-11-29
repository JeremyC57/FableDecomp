// GlobalMethodTailThunk_0122a9f0() -- the atexit destructor of the static GScratchBuffer: destroy the CScratchBuffer at 0x013CB498
// Leaf: ?GlobalMethodTailThunk_0122a9f0@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122A9F0: `mov ecx,offset GScratchBuffer ; jmp` the CInitBaseClass destructor 0x0099A410
//   (CScratchBuffer's destructor is the compiler-generated one, only its base's; Ego_r and FableWin name this function `dynamic
//   atexit destructor for 'GScratchBuffer'`, next to GInkeyBuffer's, as retail puts 0x0122A9F0 after 0x0122A9E0).
// Datum: ?GScratchBuffer@@3VCScratchBuffer@@A (Ego_d PUB32; the Ego_r / FableWin initializer and atexit destructor names).
// Layout: no shared CScratchBuffer header exists, so the class is modelled here: retail RTTI .?AVCScratchBuffer@@ : CInitBaseClass :
//   CBaseClass (ghidra_out/rtti_bases.tsv), Ego_r.pdb sizeof 20 (base 8, Buffer +0x08, Locked +0x0C, NoBytes +0x10). The qualified
//   base-destructor call is the direct `jmp` (the landed 0x0122A9E0 shape).
#include "engine/CInitBaseClass.h"
class CScratchBuffer : public CInitBaseClass {          // vtable 0x0129C790
    unsigned char* Buffer;                              // +0x08
    bool           Locked;                              // +0x0C
    long           NoBytes;                             // +0x10
};
extern CScratchBuffer GScratchBuffer;                   // 0x013CB498
void __fastcall GlobalMethodTailThunk_0122a9f0()
{
    GScratchBuffer.CInitBaseClass::~CInitBaseClass();
}
// Naming (NF497, 2026-11-29): datum ?g_AutoTinyThunkObject_013cb498@@3UAutoTinyThunkTarget@@A -> ?GScratchBuffer@@3VCScratchBuffer@@A
//   and callee ?Invoke_0099a410@AutoTinyThunkTarget@@QAEXXZ -> ??1CInitBaseClass@@UAE@XZ (0x0099A410's PDB spelling, both PDB sets): the
//   stand-in AutoTinyThunkTarget model is replaced by engine/CInitBaseClass.h and a local CScratchBuffer model, as NF496 did for
//   0x0122A9E0; the object is the same two instructions under the two renames.
