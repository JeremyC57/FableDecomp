// CTBaseSingleton<CConsole>::`dynamic initializer for 'PClass'' -- the static's dynamic initializer: the inline default constructor's zero stores fold away (the static is
//   zero-initialised), so it only registers the atexit destructor 0x0122A900 with _atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) @ 0x012241C0, 12 bytes (push of the atexit destructor, call _atexit 0x004012BC, pop, ret).
// Option S owner (NF504, R502-7 (b)): VC7.1 emits a static's dynamic initializer (_$E1) and its atexit destructor (_$E2) only in
//   the TU that defines it, so this one definition produces both: 0x0122A900 (CTBaseSingleton<CConsole>::`dynamic atexit destructor for 'PClass'') is graded as the thin row
//   01/22/global_Release013caa40_0122a900.cpp (it includes this file), and the datum is defined once.
// Identity: the retail atexit destructor names the static at 0x013CAA40; its spelling there is ?PClass@?$CTBaseSingleton@VCConsole@@@@0V?$CCountedPointer@VCConsole@@@@A (tracker PDB spelling at
//   that address; name sets: Ego_d carved). Ego_r.pdb: `dynamic initializer for` / `dynamic atexit destructor for`
//   'CTBaseSingleton<CConsole>::PClass' in lib_console2.obj.
//   Was the stand-in CStatic_0122a900 / g_CStatic_0122a900_0122a900 (a descriptive static whose destructor was left undefined).
#include "engine/CTBaseSingleton.h"
class CConsole;

template<class T> CCountedPointer<T> CTBaseSingleton<T>::PClass;
template CCountedPointer<CConsole> CTBaseSingleton<CConsole>::PClass;   // 0x013CAA40
