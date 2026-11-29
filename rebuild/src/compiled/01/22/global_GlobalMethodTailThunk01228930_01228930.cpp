// GlobalMethodTailThunk_01228930() -- the atexit destructor of the static GGame: destroy the CGame at 0x013B83D0
// Leaf: ?GlobalMethodTailThunk_01228930@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x01228930: `mov ecx,offset GGame ; jmp` the CInitBaseClass destructor 0x0099A410 (CGame's
//   destructor is the compiler-generated one, only its base's; Ego_r and FableWin name this function `dynamic atexit destructor for
//   'GGame'`, and the initializer 0x01219F00 registers it with atexit).
// Datum: ?GGame@@3VCGame@@A (Ego_d PUB32; the Ego_r / FableWin initializer and atexit destructor names; RTTI .?AVCGame@@ :
//   CInitBaseClass : CBaseClass), from engine/CGame.h under its landed opt-in. The qualified base-destructor call is the direct `jmp`
//   (the landed 0x0122A9E0 shape: it names neither ??1CGame nor ??_G).
#define FABLE_RETAIL_CGAME_CORE_PASS23
#include "engine/CGame.h"
extern CGame GGame;                                     // 0x013B83D0
void __fastcall GlobalMethodTailThunk_01228930()
{
    GGame.CInitBaseClass::~CInitBaseClass();
}
// Naming (NF497, 2026-11-29): datum ?g_AutoTinyThunkObject_013b83d0@@3UAutoTinyThunkTarget@@A -> ?GGame@@3VCGame@@A and callee
//   ?Invoke_0099a410@AutoTinyThunkTarget@@QAEXXZ -> ??1CInitBaseClass@@UAE@XZ (0x0099A410's PDB spelling, both PDB sets): the stand-in
//   AutoTinyThunkTarget model is replaced by the shared header, as NF496 did for 0x0122A9E0; the object is the same two instructions
//   under the two renames.
