// GlobalMethodTailThunk_0122a9e0() -- the atexit destructor of the static GInkeyBuffer: destroy the CInkeyBuffer at 0x013CB2F8
// Leaf: ?GlobalMethodTailThunk_0122a9e0@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122A9E0: `mov ecx,offset GInkeyBuffer ; jmp` the CInitBaseClass destructor 0x0099A410
//   (CInkeyBuffer's implicit destructor is its base's; Ego_r and FableWin name this function `dynamic atexit destructor for
//   'GInkeyBuffer'`, the initializer 0x01224250 registers it).
// Datum: engine/CInkeyBuffer.h `extern CInkeyBuffer GInkeyBuffer;` (Ego_d PUB32 ?GInkeyBuffer@@3VCInkeyBuffer@@A; the initializer
//   0x01224250 defines it). The qualified base-destructor call is the direct `jmp` (CInkeyBuffer's own implicit destructor would
//   also emit its ??_G / ??1 COMDATs into this object).
#include <stddef.h>                                     // wchar_t (VC7.1 default: unsigned short) for engine/CInkeyBuffer.h
#include "engine/CInkeyBuffer.h"
void __fastcall GlobalMethodTailThunk_0122a9e0()
{
    GInkeyBuffer.CInitBaseClass::~CInitBaseClass();
}
// Naming (NF496, 2026-11-29): datum ?g_AutoTinyThunkObject_013cb2f8@@3UAutoTinyThunkTarget@@A -> ?GInkeyBuffer@@3VCInkeyBuffer@@A (Ego_d PUB32; Ego_r / FableWin initializer and atexit destructor names; engine/CInkeyBuffer.h) and callee ?Invoke_0099a410@AutoTinyThunkTarget@@QAEXXZ -> ??1CInitBaseClass@@UAE@XZ (0x0099A410's PDB spelling; virtual through CBaseClass's virtual destructor): the stand-in AutoTinyThunkTarget model is replaced by the shared header; the object is the same two instructions under the two renames.
