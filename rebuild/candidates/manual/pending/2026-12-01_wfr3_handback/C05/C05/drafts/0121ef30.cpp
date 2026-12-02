// dynamic initializer for CStatic_009e5200 g_CStatic_009e5200_013badb4 @ 0x013BADB4 -- default-constructs it out of line, then registers its destructor with atexit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121EF30, oracle length 22 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov ecx, 0x13badb4 ; call 0x9e5200 ; push 0x1229b20 ; call 0x4012bc ; pop ecx ; ret 
// Compiler-generated `??__E` dynamic initializer for one static-storage CSymbolMap living at 0x013BADB4: it default-constructs it out
// of line (CSymbolMap::CSymbolMap 0x009E5200, Ego_r.pdb ??0CSymbolMap@@QAE@XZ) and registers the destructor thunk @ 0x01229B20
// (`mov ecx,offset object ; jmp ~CSymbolMap`, landed separately) with _atexit @ 0x004012BC. Reconstructing the global definition
// below makes VC7.1 emit this exact function (and the thunk) from the .CRT$XCU table.
// wfr3 C05: the stand-in CStatic_009e5200 gives way to engine/CSymbolMap.h (the type the landed reader 0x0077F510 GetDoorTypeSymbolMap
// gives this object, under the same descriptive name g_DoorTypeSymbolMap: the door-type symbol map loaded from thing_def.h).
// Leaf: _$E1
#include "engine/CSymbolMap.h"

CSymbolMap g_DoorTypeSymbolMap;                  // 0x013BADB4
