// CBase_0062e900_Derived_008ced90::`scalar deleting destructor'(unsigned int) -- non-virtual: 2 members destroyed out of line, CBase_0062e900::~CBase_0062e900, flag-tested delete
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CED90, oracle length 54 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+0x11c] ; call CMember_00a01c10::~CMember_00a01c10 ; lea ecx,[esi+0x114] ; call CMember_00a01c10::~CMember_00a01c10 ; mov ecx,esi ; call CBase_0062e900::~CBase_0062e900 ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// `??_G` of a NON-polymorphic class (no vtable store anywhere): VC7.1 emits a scalar deleting
// destructor for any class with a non-trivial destructor that a translation unit deletes. The
// implicit destructor is inlined: members at +0x11c, +0x114 are destroyed in reverse
// declaration order, then the base class destructor @ 0x0062E900 runs, and bit 0 of the flag
// argument selects the flag-tested operator delete @ 0x00BFE9BC. The manifest label (`vector
// deleting destructor`) is propagated; names come from the destructor labels when unique.
// One of 15 bodies of this shape.
// Leaf: ??_GCCreatureAction_BattleChargeImpact@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ??_GCBase_0062e900_Derived_008ced90@@QAEPAXI@Z).
// TU: written by the compiler with the class table; thin row of 0x008CE4B0 (Option S, the 0x004FB310 form).
#include "../src/compiled/00/8c/CCreatureActionBattleChargeImpact_CCreatureActionBattleChargeImpact_008ce4b0.cpp"
