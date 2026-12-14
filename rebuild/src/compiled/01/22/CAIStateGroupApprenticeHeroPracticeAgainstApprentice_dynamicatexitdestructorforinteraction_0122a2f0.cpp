// Leaf: _$E2
// Flags: /O2 /Oy /W3
// The owner registers its function-local interaction string's true destructor.
// Identity: Ego_r.pdb `CAIStateGroup_ApprenticeHero::PracticeAgainstApprentice'::`43'::`dynamic atexit destructor for 'interaction''
//   (FableWin.pdb the same name in scope `61'): the atexit destructor of PracticeAgainstApprentice's function-local
//   `static CCharString interaction("")` (0x0092A3F0), 10 bytes: the static's address into ecx, then a jump to ~CCharString. Was the lookup name
//   DynamicInit_013bb6a4 (the wrong phase of the lifetime).
// TU (Option S thin row, owner 0x0092A3F0; pass 33 kit g13): the compiler emits this function as _$E2 only from the static's definition
//   in its function's translation unit, included below with no code of its own; one object per TU in link sets (the owner's own
//   strong definitions in this object are that TU's, not a second owner).
#include "../src/compiled/00/92/CAIStateGroupApprenticeHero_PracticeAgainstApprentice_0092a3f0.cpp"
